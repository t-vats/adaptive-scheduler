# Adaptive FIFO CPU Scheduler using eBPF and sched_ext

A Linux kernel scheduling project that implements a batch-oriented FIFO scheduler with adaptive time slices using the Linux `sched_ext` framework and eBPF.

**Author:** Tarang Vats  
**University:** Stony Brook University  
**Course:** CSE 506 — Operating Systems

## Project Overview

Traditional fixed-time-slice scheduling does not dynamically adjust CPU allocation based on individual task execution behavior. This project explores an adaptive scheduling approach that adjusts per-task time slices while retaining FIFO-based dispatch.

The implementation is evaluated against a fixed-slice FIFO scheduler and the default Linux scheduler.

## Key Features

- Kernel-level CPU scheduling using eBPF and sched_ext.
- FIFO-based task dispatch.
- Dynamic per-task time-slice adjustment.
- CPU execution-time tracking.
- Per-task state management using BPF task storage.
- Userspace scheduler loading using libbpf.
- Kernel tracing for scheduler behavior verification.
- Performance benchmarking under CPU-intensive and hostile workloads.
- Starvation-risk and thread-fairness evaluation.

## Scheduling Parameters

| Parameter | Value |
|---|---|
| Initial time slice | 5 ms |
| Minimum time slice | 2 ms |
| Maximum time slice | 20 ms |
| Adjustment step | 1 ms |
| Dispatch policy | FIFO |

## Scheduler Architecture

The scheduler uses eBPF struct_ops callbacks to manage task scheduling.

- `select_cpu()` — Selects a CPU for task execution.
- `enqueue()` — Inserts tasks into the global dispatch queue.
- `running()` — Records execution information for runtime tracking.
- `stopping()` — Evaluates task execution behavior and updates the stored time slice.

A userspace loader attaches the scheduler to the Linux kernel through libbpf.

## Repository Structure

```text
cse506-scheduler/
├── src/
│   ├── adaptive.bpf.c
│   ├── adaptive_loader.c
│   ├── fifo.bpf.c
│   ├── loader.c
│   └── vmlinux.h
├── benchmarks/
│   └── starvation.py
├── results/
│   ├── generate_graphs.py
│   ├── graphs/
│   └── Experimental results
├── .gitignore
└── README.md
```

## Development Environment

- Linux with sched_ext support
- ARM64 Ubuntu virtual machine
- UTM virtualization
- Clang and GCC
- libbpf
- bpftool
- Python 3

## Build Instructions

Navigate to the source directory:

```bash
cd src
```

Compile the baseline FIFO scheduler:

```bash
clang -O2 -g -target bpf -D__TARGET_ARCH_arm64 -I. -c fifo.bpf.c -o fifo.bpf.o
gcc loader.c -o loader -lbpf -lelf -lz
```

Compile the adaptive scheduler:

```bash
clang -O2 -g -target bpf -D__TARGET_ARCH_arm64 -I. -c adaptive.bpf.c -o adaptive.bpf.o
gcc adaptive_loader.c -o adaptive_loader -lbpf -lelf -lz
```

## Running the Scheduler

Ensure that another sched_ext scheduler is not already active.

Run the baseline scheduler:

```bash
sudo ./loader
```

Alternatively, run the adaptive scheduler:

```bash
sudo ./adaptive_loader
```

From another terminal, verify the scheduler state:

```bash
cat /sys/kernel/sched_ext/state
cat /sys/kernel/sched_ext/root/ops
```

## Experimental Evaluation

Three scheduling configurations were evaluated:

1. Default Linux scheduler
2. Fixed-slice FIFO scheduler
3. Adaptive FIFO scheduler

The evaluation considers:

- CPU throughput
- Average latency
- Maximum latency
- P95 and P99 latency
- Completed tasks
- Delays exceeding 100 ms
- Thread fairness
- Behavior under hostile workloads

Raw experimental results and generated graphs are available in the `results/` directory.

## Experimental Visualizations

### CPU Throughput

![CPU Throughput](results/graphs/cpu_throughput.png)

### Maximum CPU Benchmark Latency

![CPU Maximum Latency](results/graphs/cpu_max_latency.png)

### Hostile Workload Average Latency

![Hostile Workload Average Latency](results/graphs/hostile_avg_latency.png)

### Hostile Workload P99 Latency

![Hostile Workload P99 Latency](results/graphs/hostile_p99_latency.png)

### Thread Fairness

![Thread Fairness](results/graphs/thread_fairness.png)

## Limitations

- Experiments were conducted inside an ARM64 virtual machine.
- Increasing time slices for CPU-intensive tasks can introduce fairness and starvation concerns.
- Performance depends on workload characteristics and kernel configuration.
- Recorded time-slice updates demonstrate changes to stored scheduling parameters, rather than guaranteed uninterrupted CPU execution durations.
- Experimental observations do not establish a universal starvation-free guarantee.

## Future Work

- Latency-aware scheduling.
- Improved starvation prevention.
- Multi-core load balancing.
- Dynamic workload classification.
- Evaluation on bare-metal Linux systems.

## References

- [Linux sched_ext Documentation](https://docs.kernel.org/scheduler/sched-ext.html)
- [sched_ext Reference Implementations](https://github.com/sched-ext/scx)
- [libbpf](https://github.com/libbpf/libbpf)

## Author

**Tarang Vats**  
M.S. in Computer Science  
Stony Brook University

[GitHub Profile](https://github.com/t-vats)
