#ifndef CSTD_RING_BUFFER_H
#define CSTD_RING_BUFFER_H

#include <stddef.h>

struct ring_buffer;  // opaque

struct ring_buffer* new_ring_buffer(size_t elem_size, size_t capacity); // NULL on bad args/alloc failure
void free_ring_buffer(struct ring_buffer* rb);                          // NULL-safe
int insert_ring_buffer(struct ring_buffer* rb, const void* val);       // 0 ok, -1 if NULL arg or full
int get_ring_buffer(struct ring_buffer* rb, void* out);                // 0 ok, -1 if NULL arg or empty

#endif
