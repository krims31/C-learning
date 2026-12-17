#include <stddef.h>
#include <stdlib.h>
#include "dynamic_array.h"

int da_init(DynamicArray *arr, size_t initial_capacity) {
  if (arr == NULL) {
    return 1;
  }

  arr->data = NULL;
  arr->size = 0;
  arr->capacity = 0;

  if (initial_capacity > 0) {
    arr->data = malloc(initial_capacity * sizeof(int));

    if (arr->data == NULL) {
      return 1;
    }
    arr->capacity = initial_capacity;
  }

 return 0; 
}

int da_push(DynamicArray *arr, int value) {
  if (arr == NULL) {
    return 1;
  }

  if (arr->size == arr->capacity) {
    size_t new_capacity;

    if (arr->capacity == 0) {
      new_capacity = 1;
    } else {
      new_capacity = arr->capacity * 2;
    }
    int *new_data = realloc(arr->data, new_capacity * sizeof(int));

    if (new_data == NULL) {
      return 1;
    }

    arr->data = new_data;
    arr->capacity = new_capacity;
  }
  
  arr->data[arr->size] = value;
  arr->size++;
  return 0;
}

int da_get(const DynamicArray *arr, size_t index, int *out) {
 if (arr == NULL || out == NULL) {
  return 1;
 }

 if (index >= arr->size) {
  return 1;
 }
 *out = arr->data[index];
 return 0; 
}

void da_free(DynamicArray *arr) {
  if (arr == NULL) {
    return;
  }

  free(arr->data);

  arr->data = NULL;
  arr->size = 0;
  arr->capacity = 0;
}
