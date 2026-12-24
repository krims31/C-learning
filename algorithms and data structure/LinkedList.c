#include <complex.h>
#include <stdio.h>
#include <stdlib.h>
typedef struct Node {
  int val;
  struct Node *next;
} Node;

Node *create(int val) {
  Node *p = malloc(sizeof(Node));

  if (!p) exit(1);

  p->val = val;
  p->next = NULL;
  return p;
}

void append(Node *p, int val) {
  if (p == NULL) return;
  while (p->next != NULL) p = p->next;
  p->next = create(val);
}

void freeList(Node *p) {
  while (p != NULL) {
    Node *temp = p;
    p = p->next;
    free(temp);
  }
}

void printList(Node *p) {
  for (; p != NULL; p = p->next) {
    printf("%d ", p->val);
  }
  printf("\n");
}

int main() {
  Node *head = create(10);

  append(head, 20);
  append(head, 30);

  printList(head);
  freeList(head);
  head = NULL;
  return 0;
}
