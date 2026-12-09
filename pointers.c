#include <stdio.h>

int main(void) {
  int x = 10;

  int *px = &x;

  printf("Address = %p \t value = %d \n", px, *px);
  return 0;
}
