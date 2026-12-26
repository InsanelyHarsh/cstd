#ifndef STACK_H
#define STACK_H

#include <stddef.h>
#include <stdbool.h>

typedef struct {
    void   *data;      // element buffer
    size_t  size;      // number of elements stored
    size_t  capacity;  // number of elements the buffer can hold
    size_t  elem_size; // size of one element in bytes
} Stack;

Stack* stack_new(size_t elem_size, size_t cap);   // NULL if elem_size or cap is 0, or on alloc failure

int stack_push(Stack* st, const void* element);   // 0 on success, -1 on NULL or alloc failure
int stack_pop(Stack* st, void* out);              // 0 on success, -1 if empty; out may be NULL
void* stack_top(const Stack* st);                 // NULL if empty; invalidated by the next push
size_t stack_size(const Stack* st);
bool stack_empty(const Stack* st);

void stack_free(Stack* st);

#endif
