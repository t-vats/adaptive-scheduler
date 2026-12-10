#include "vmlinux.h"
#include <bpf/bpf_helpers.h>
#include <bpf/bpf_tracing.h>

char LICENSE[] SEC("license") = "GPL";

#define MIN_SLICE 2000000ULL
#define MAX_SLICE 20000000ULL
#define INIT_SLICE 5000000ULL
#define STEP 1000000ULL

struct task_data{
	u64 slice;
	u64 start_runtime;
	u64 assigned_slice;
	u64 started;
};

struct{
	__uint(type, BPF_MAP_TYPE_TASK_STORAGE);
	__uint(map_flags, BPF_F_NO_PREALLOC);
	__type(key, int);
	__type(value, struct task_data);
} slices SEC(".maps");

SEC("struct_ops/select_cpu")
s32 BPF_PROG(adaptive_select_cpu, struct task_struct *p, s32 prev_cpu, u64 wake_flags){
	return prev_cpu;
}

SEC("struct_ops/enqueue")
void BPF_PROG(adaptive_enqueue, struct task_struct *p, u64 enq_flags){
	struct task_data *d;
	u64 slice = INIT_SLICE;

	d = bpf_task_storage_get(&slices, p, 0, BPF_LOCAL_STORAGE_GET_F_CREATE);
	if(d) {
		if(d->slice == 0)
			d->slice = INIT_SLICE;
		slice = d->slice;
	}
	scx_bpf_dsq_insert(p, SCX_DSQ_GLOBAL, slice, enq_flags);
}

SEC("struct_ops/running")
void BPF_PROG(adaptive_running, struct task_struct *p){
	struct task_data *d;
	d = bpf_task_storage_get(&slices, p,0,0);
	if(!d)
		return;
	d->start_runtime = p->se.sum_exec_runtime;
	d->assigned_slice = p->scx.slice;
	d->started = 1;
}
SEC("struct_ops/stopping")
void BPF_PROG(adaptive_stopping, struct task_struct *p, bool runnable){
	struct task_data *d;
u64 old, consumed, now;
	d = bpf_task_storage_get(&slices, p, 0, 0);
	if(!d || !d->started)
		return;
	d->started = 0;
	now = p->se.sum_exec_runtime;

	if(now < d->start_runtime)
		return;
	consumed = now - d->start_runtime;
	old = d->slice;

	if(runnable){
		if(d->assigned_slice > 0 && consumed >= d->assigned_slice * 9 / 10){
			if(d->slice < MAX_SLICE)
				d->slice += STEP;
			if(d->slice > MAX_SLICE)
				d->slice = MAX_SLICE;
		}
	}
	else {
		if(d->slice > MIN_SLICE)
			d->slice -= STEP;
		if(d->slice < MIN_SLICE)
			d->slice = MIN_SLICE;
	}
	if(old != d->slice)
		bpf_printk("pid=%d slice=%llu -> %llu", p->pid, old, d->slice);
}

SEC(".struct_ops")
struct sched_ext_ops adaptive_ops = {
	.select_cpu = (void *)adaptive_select_cpu,
	.enqueue = (void *)adaptive_enqueue,
	.running = (void *)adaptive_running,
	.stopping = (void *) adaptive_stopping,
	.name = "adaptive_fifo"
};
