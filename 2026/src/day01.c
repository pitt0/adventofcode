#include "utils.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct _node {
  int value;
  int count;
} Node;

size_t count_spaces(const char *input) {
  size_t count = 0;
  for (const char *p = input; *p != '\0'; p++) {
    if (isspace((unsigned char)*p))
      count++;
  }
  return count;
}

int parse_numbers(int *numbers, const char *input, const size_t max_count) {
  const char *p = input;
  size_t i = 0;
  int offset = 0;
  while (i < max_count && sscanf(p, "%d%n", &numbers[i], &offset) == 1) {
    p += offset;
    i++;
  }
  return i;
}

size_t count_set_items(int *numbers, size_t length) {
  if (length == 0)
    return 0;

  size_t count = 1;
  for (size_t i = 0; i < length - 1; i++) {
    if (numbers[i] != numbers[i + 1]) {
      count++;
    }
  }
  return count;
}

int cmp_nums(const void *a, const void *b) {
  int x = *(const int *)a;
  int y = *(const int *)b;

  return (x > y) - (x < y);
}

int cmp_nodes(const void *a, const void *b) {
  Node nodeA = *(const Node *)a;
  Node nodeB = *(const Node *)b;

  // desceding order
  return nodeA.count - nodeB.count;
}

int main() {
  char *input = read_file("./inputs/day01.txt", NULL);
  const size_t max_count = count_spaces(input) + 1;

  int *numbers = malloc(max_count * sizeof(int));
  if (numbers == NULL) {
    perror("malloc");
    return EXIT_FAILURE;
  }

  const size_t count = parse_numbers(numbers, input, max_count);

  qsort(numbers, count, sizeof(int), cmp_nums);
  const size_t u_count = count_set_items(numbers, count);
  Node *nodes = malloc(u_count * sizeof(Node));
  if (nodes == NULL) {
    perror("malloc");
    free(numbers);
    return EXIT_FAILURE;
  }

  size_t node_count = 0, el_count = 0;
  for (int i = 0; i < (int)count; i++) {
    el_count++;
    if (numbers[i] != numbers[i + 1] || i == (int)count - 1) {
      nodes[node_count++] = (Node){.count = el_count, .value = numbers[i]};
      el_count = 0;
    }
  }
  free(numbers);

  qsort(nodes, u_count, sizeof(Node), cmp_nodes);
  long long mul = 1;
  for (int i = 0; i < 3; i++)
    mul *= nodes[i].value;

  free(nodes);
  printf("The final value is %lld\n", mul);
}
