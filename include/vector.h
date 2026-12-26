#ifndef CSTD_VECTOR_H
#define CSTD_VECTOR_H

#include <stddef.h>

typedef struct vector {
    void* ptr;        // element buffer
    size_t size;      // number of elements stored
    size_t capacity;  // number of elements the buffer can hold
    size_t elem_size; // size of one element in bytes
} vector;

vector* vec_new(size_t elem_size, size_t capacity);
int vec_push(vector* v, const void* elem);      // 0 on success, -1 on alloc failure
void* vec_get(const vector* v, size_t i);       // NULL if out of bounds
int vec_pop(vector* v, void* out);              // 0 on success, -1 if empty; out may be NULL
size_t vec_len(const vector* v);
void vec_free(vector* v);
void vec_set_at(vector* v, size_t idx, void* val);


#endif