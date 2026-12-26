
#ifndef STACK_H
#define STACK_H

#include <stdlib.h>
#include <stdbool.h>

// elem_size, size & capacity
typedef struct {
    void   *data;
    size_t  size;
    size_t  capacity;
    size_t  elem_size;
} Queue;

Queue* queue_new(size_t elem_size, size_t cap);

void queue_push(Queue* st, void* element);
void* queue_pop(Queue* st);
void* queue_top(Queue* st);
size_t queue_size(Queue* st);
bool queue_empty(Queue* st);

void queue_free(Queue* st);

#endif