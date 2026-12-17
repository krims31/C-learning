#include <assert.h>
#include <stdio.h>
#include "dynamic_array.h"

void test_capacity_zero() {
  DynamicArray arr;

  int rc = da_init(&arr, 0);

  assert(arr.size == 0);
  assert(arr.capacity == 0);
  assert(arr.data == NULL);

  assert(rc == 0);

  rc = da_push(&arr, 42);

  assert(rc == 0);

  assert(arr.size == 1);

  assert(arr.capacity == 1);

  assert(arr.data != NULL);

  assert(arr.data[0] == 42);

  da_free(&arr);
}

void test_capacity_four() {
  DynamicArray arr;

  int rc = da_init(&arr, 4);

  assert(rc == 0);

  assert(arr.capacity == 4);

  assert(arr.size == 0);

  rc = da_push(&arr, 7);

  assert(rc == 0);

  assert(arr.size == 1);

  assert(arr.data[0] == 7);

  assert(arr.capacity == 4);

  da_free(&arr);
}

void test_doubling() {
 DynamicArray arr;

 int rc = da_init(&arr, 2);
 assert(rc == 0);
 assert(arr.capacity == 2);
 assert(arr.size == 0);

 rc = da_push(&arr, 10);
assert(rc == 0);
  assert(arr.size == 1);
  assert(arr.capacity == 2);
  assert(arr.data[0] == 10);

  rc = da_push(&arr, 20);
  assert(rc == 0);
  assert(arr.size == 2);
  assert(arr.capacity == 2);
  assert(arr.data[1] == 20);

  rc = da_push(&arr, 30);
  assert(rc == 0);
  assert(arr.size == 3);
  assert(arr.capacity == 4); 
  assert(arr.data[2] == 30);

  rc = da_push(&arr, 40);
  assert(rc == 0);
  assert(arr.size == 4);
  assert(arr.capacity == 4);
  assert(arr.data[3] == 40);

  rc = da_push(&arr, 50);
  assert(rc == 0);
  assert(arr.size == 5);
  assert(arr.capacity == 8);
  assert(arr.data[4] == 50);

  // All data after realloc
  assert(arr.data[0] == 10);
  assert(arr.data[1] == 20);
  assert(arr.data[2] == 30);
  assert(arr.data[3] == 40);
  assert(arr.data[4] == 50);

  da_free(&arr);
}

void test_get() {
  DynamicArray arr;

  int rc = da_init(&arr, 4);

  assert(rc == 0);

  assert(da_push(&arr, 42) == 0);

  assert(da_push(&arr, 10) == 0);

  assert(da_push(&arr, 20) == 0);

  int val;

  assert(da_get(&arr, 0, &val) == 0);

  assert(val == 42);

  assert(da_get(&arr, 1, &val) == 0);

  assert(val == 10);

  assert(da_get(&arr, 2, &val) == 0);

  assert(val == 20);

  assert(da_get(&arr, 100, &val) == 1);

  assert(da_get(&arr, arr.size, &val) == 1);

  assert(da_get(NULL, 0, &val) == 1);  

  assert(da_get(&arr, 0, NULL) == 1);

  da_free(&arr);
}

void test_errors() {
  assert(da_init(NULL, 5) == 1);
  assert(da_push(NULL, 5) == 1);

  da_free(NULL);
}

int main () {
  test_capacity_zero();
  test_capacity_four();
  test_doubling();
  test_get();
  test_errors();
  return 0;
}
