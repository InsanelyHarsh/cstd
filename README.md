# cstd

A small C library of generic data structures. Right now only `vector` is implemented. `map`, `linkedlist`, `allocator` and `cstd_string` are placeholders.

## Build

```sh
make          # builds build/libcstd.a
make clean    # removes build/
```

Requires `gcc` and `make`. Compiled with `-Wall -Wextra -std=c11`.

## Using it in your program

```sh
gcc -Ipath/to/cstd/include main.c path/to/cstd/build/libcstd.a -o main
```

## Vector

A growable array that stores elements of any type. You give the size of one element when you create it, and values are copied in and out by pointer.

```c
#include <stdio.h>
#include "vector.h"

int main(void) {
    vector* v = vec_new(sizeof(int), 0);   // capacity 0: allocates on first push
    if (v == NULL) return 1;

    for (int i = 0; i < 10; i++) {
        if (vec_push(v, &i) != 0) return 1; // copies the int into the vector
    }

    int* third = vec_get(v, 2);             // pointer into the vector, NULL if out of bounds
    printf("v[2] = %d\n", *third);

    int replacement = 42;
    vec_set_at(v, 2, &replacement);

    int last;
    vec_pop(v, &last);                       // removes the last element and copies it to `last`
    printf("popped %d, len now %zu\n", last, vec_len(v));

    vec_free(v);                             // frees the buffer and the vector itself
    return 0;
}
```

### API

| Function | Description |
| --- | --- |
| `vector* vec_new(size_t elem_size, size_t capacity)` | Creates a vector. Returns `NULL` if `elem_size` is 0 or allocation fails. |
| `int vec_push(vector* v, const void* elem)` | Appends a copy of `*elem`. Doubles capacity when full. Returns 0, or -1 on allocation failure. |
| `void* vec_get(const vector* v, size_t i)` | Returns a pointer to element `i`, or `NULL` if out of bounds. |
| `void vec_set_at(vector* v, int idx, void* val)` | Overwrites element `idx` with a copy of `*val`. |
| `int vec_pop(vector* v, void* out)` | Removes the last element and copies it to `out` (`out` may be `NULL`). Returns 0, or -1 if empty. |
| `size_t vec_len(const vector* v)` | Number of elements. |
| `void vec_free(vector* v)` | Frees the vector. Safe to call with `NULL`. |

Pointers returned by `vec_get` become invalid after a `vec_push` that grows the buffer.
