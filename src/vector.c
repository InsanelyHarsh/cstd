#include <string.h>
#include <stdlib.h>
#include "vector.h"

// TODO: shrink buffer on pop

vector* vec_new(size_t elem_size, size_t capacity) {
    if (elem_size == 0) return NULL;

    /*
    what is use of this init?
    why not - sizeof(struct vector) ??
    */
    vector* v = malloc(sizeof(*v));

    if (v == NULL) return NULL;

    /*
    learning - init properly
    */
    v->size = 0;
    v->capacity = capacity;
    v->elem_size = elem_size;
    v->ptr = NULL;

    if (capacity > 0) {
        v->ptr = malloc(elem_size * capacity);
        /*
        check allocation
        */
        if (v->ptr == NULL) {
            free(v);
            return NULL;
        }
    }

    return v;
}

/*
const void* elem
void* elem
*/
int vec_push(vector* v, const void* elem) {
    if (v->size == v->capacity) {
        size_t new_cap = v->capacity ? v->capacity * 2 : 4;
        void* p = realloc(v->ptr, new_cap * v->elem_size);
        if (p == NULL) return -1;
        v->ptr = p;
        v->capacity = new_cap;
    }

    /*
    reallocation & memcpy
    */
    memcpy((char*)v->ptr + v->size * v->elem_size, elem, v->elem_size);
    v->size++;
    return 0;
}

void vec_set_at(vector* v, size_t idx, void* val) {
    if (v == NULL) return;

    if (idx > v->size) return;

    //TODO: learn
    // *((char*)v->ptr + idx*v->elem_size) = val;
    // You cannot assign a void* directly to a memory location containing the element. Use memcpy().
    memcpy((char*)v->ptr + idx * v->elem_size, val, v->elem_size);

}

void* vec_get(const vector* v, size_t i) {
    if (i >= v->size) return NULL;
    return (char*)v->ptr + i * v->elem_size;
}

int vec_pop(vector* v, void* out) {
    if (v->size == 0) return -1;
    v->size--;
    /*
    what is void* out?
    */
    if (out != NULL) {
        memcpy(out, (char*)v->ptr + v->size * v->elem_size, v->elem_size);
    }
    return 0;
}

size_t vec_len(const vector* v) {
    return v->size;
}

void vec_free(vector* v) {
    if (v == NULL) return;
    free(v->ptr);
    free(v);
}

