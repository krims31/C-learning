#ifndef DYNAMIC_ARRAY_H
#define DYNAMIC_ARRAY_H

#include <stddef.h>

typedef struct {
  int *data;
  size_t size;
  size_t capacity; 
} DynamicArray;

int da_init(DynamicArray *arr, size_t initial_capacity);
int da_push(DynamicArray *arr, int value);
int da_get(const DynamicArray *arr, size_t index, int *out);
void da_free(DynamicArray *arr);

#endif
