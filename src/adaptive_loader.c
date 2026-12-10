#include <stdio.h>
#include <unistd.h>
#include <bpf/libbpf.h>

int main(void)
{
	struct bpf_object *obj;
	struct bpf_map *map;
	struct bpf_link *link;
	int err;
	
	obj = bpf_object__open_file("adaptive.bpf.o", NULL);
	
	err = libbpf_get_error(obj);
	if (err) {
		fprintf(stderr, "Open failed: %d\n", err);
		return 1;
		}
 err = bpf_object__load(obj);
 
 if(err) {
	fprintf(stderr, "Load failed: %d\n", err);
	bpf_object__close(obj);
	return 1;
	}

 map = bpf_object__find_map_by_name(obj, "adaptive_ops");
 if(!map) {
	fprintf(stderr, "scheduler map not found\n");
	bpf_object__close(obj);
	return 1;
}
link = bpf_map__attach_struct_ops(map);
err = libbpf_get_error(link);

if(err){
	fprintf(stderr, "Attach failed: %d\n", err);
	bpf_object__close(obj);
	return 1;
}
printf("FIFO scheduler attached!\n");

sleep(300);
bpf_link__destroy(link);
bpf_object__close(obj);

return 0;
}
