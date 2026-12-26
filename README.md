# cstd

A small C library of generic data structures and algorithms. Containers store elements of any type: you pass the element size and values are copied in and out by pointer.

## Contents

| Header | What it is |
| --- | --- |
| `vector.h` | Growable array |
| `ring_buffer.h` | Fixed-capacity FIFO queue |
| `linkedlist.h` | Singly linked list |
| `map.h` | Hash map |
| `heap.h` | Max-heap helpers (`build_heap`, `heap_pop`) |
| `sort.h` | `merge_sort`, `quick_sort` (`heap_sort` is a stub) |

`allocator.h` and `cstd_string.h` are placeholders.

## Build

```sh
make          # builds build/libcstd.a
make clean
```

## Use

```sh
gcc -Ipath/to/cstd/include main.c path/to/cstd/build/libcstd.a -o main
```

```c
#include "vector.h"

vector* v = vec_new(sizeof(int), 0);
int x = 5;
vec_push(v, &x);
int* first = vec_get(v, 0);
vec_free(v);
```

See the headers for the full API.
