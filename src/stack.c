#include "stack.h"
#include <stdlib.h>
#include <string.h>

Stack* stack_new(size_t elem_size, size_t cap) {
    if (elem_size == 0 || cap == 0) return NULL;

    Stack* st = malloc(sizeof(Stack));
    if (st == NULL) {
        return NULL;
    }

    st->data = malloc(elem_size * cap);
    if (st->data == NULL) {
        free(st); //NOTE: forgot to clear, reviewed note
        return NULL;
    }

    st->elem_size = elem_size;
    st->capacity = cap;
    st->size = 0;

    return st;
}

int stack_push(Stack* st, const void* element) {
    if (st == NULL || element == NULL) return -1;

    if (st->size == st->capacity) {
        size_t new_cap = st->capacity * 2;
        void* p = realloc(st->data, new_cap * st->elem_size);
        if (p == NULL) return -1;
        st->data = p;
        st->capacity = new_cap;
    }

    memcpy((char*)st->data + st->size * st->elem_size, element, st->elem_size);
    st->size++;
    return 0;
}

int stack_pop(Stack* st, void* out) {
    if (st == NULL || st->size == 0) return -1;

    st->size--;
    if (out != NULL) {
        memcpy(out, (char*)st->data + st->size * st->elem_size, st->elem_size);
    }
    return 0;
}

void* stack_top(const Stack* st) {
    if (st == NULL || st->size == 0) return NULL;

    return (char*)st->data + (st->size - 1) * st->elem_size;
}

size_t stack_size(const Stack* st) {
    if (st == NULL) return 0;

    return st->size;
}

bool stack_empty(const Stack* st) {
    if (st == NULL) return true;

    return st->size == 0;
}

void stack_free(Stack* st) {
    if (st == NULL) return;

    free(st->data);
    free(st);
}
