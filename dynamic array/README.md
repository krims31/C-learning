# Dynamic Array

A dynamic array of integers implemented in C, with automatic capacity doubling.

An educational project for practicing manual memory management in C: pointers, `malloc`/`realloc`/`free`, and error handling.

## Overview

`DynamicArray` is a growable array of `int` elements. Unlike a static array, its size is not fixed at compile time — elements are added with `da_push`, and the underlying buffer grows automatically when needed.

Key properties:
- Stores `int` elements contiguously in memory.
- Grows by doubling capacity when full (amortized O(1) push).
- All memory is managed manually; call `da_free` when done.
- No hidden allocations, no global state.

## API

| Function | Description |
|---|---|
| `int da_init(DynamicArray *arr, size_t initial_capacity)` | Initializes the array and allocates a buffer for `initial_capacity` elements. Returns `0` on success, `1` on error (`arr == NULL`, or `malloc` failed). |
| `int da_push(DynamicArray *arr, int value)` | Appends `value` to the end. Doubles capacity via `realloc` when the buffer is full. Returns `0` on success, `1` on error (`arr == NULL`, or `realloc` failed). On failure, the array is left unchanged. |
| `int da_get(const DynamicArray *arr, size_t index, int *out)` | Reads the element at `index` into `*out`. Returns `0` on success, `1` on error (`arr == NULL`, `out == NULL`, or `index >= arr->size`). |
| `void da_free(DynamicArray *arr)` | Frees the internal buffer and resets the struct. Safe to call with `NULL` and safe to call twice. |

### Return convention

All functions that can fail return `int`: `0` means success, `1` means error. `da_free` returns `void` — freeing cannot fail.

## Structure

```c
typedef struct {
  int *data;       /* pointer to the heap buffer */
  size_t size;     /* number of elements currently stored */
  size_t capacity; /* number of elements the buffer can hold */
} DynamicArray;
