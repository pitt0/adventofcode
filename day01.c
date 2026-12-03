#include <stdio.h>
#include <stdlib.h>

typedef struct _node {
  int value;
  int count;
} Node;

int cmp_nums(const void *a, const void *b) {
  int x = *(const int *)a;
  int y = *(const int *)b;

  return (x > y) - (x < y);
}

int cmp_nodes(const void *a, const void *b) {
  Node nodeA = *(const Node *)a;
  Node nodeB = *(const Node *)b;

  // desceding order
  return nodeB.count - nodeA.count;
}

void fill_numbers(FILE *file, int **numbers_ptr, size_t cap,
                  size_t *count_ptr) {
  int *numbers = *numbers_ptr;
  int number;
  size_t count = *count_ptr;
  while (fscanf(file, "%d", &number) == 1) {
    if (count == cap) {
      cap *= 2;
      // numbers must be freed if realloc fails
      int *tmp = realloc(numbers, sizeof(int) * cap);
      if (tmp == NULL) {
        perror("Failed to reallocate numbers");
        free(numbers);
        fclose(file);
        exit(EXIT_FAILURE);
      }
      numbers = tmp;
    }
    numbers[count++] = number;
  }
  *count_ptr = count;
  *numbers_ptr = numbers;
}

int *parse_input(size_t *input_size) {
  FILE *input_buf = fopen("input.txt", "r");
  if (input_buf == NULL) {
    perror("fopen: input.txt");
    exit(EXIT_FAILURE);
  }

  size_t cap = 32;

  int *numbers = malloc(sizeof(int) * cap);
  if (numbers == NULL) {
    perror("Failed to allocate numbers");
    exit(EXIT_FAILURE);
  }

  fill_numbers(input_buf, &numbers, cap, input_size);
  if (*input_size == 0) {
    fprintf(stderr, "File input.txt is empty!");
  }
  fclose(input_buf);
  return numbers;
}

size_t count_single_values(const int *numbers, size_t input_size) {
  if (input_size == 0)
    return 0;
  size_t unique_count = 1;
  for (size_t i = 1; i < input_size; i++) {
    if (numbers[i] != numbers[i - 1]) {
      unique_count++;
    }
  }
  return unique_count;
}

int main() {
  size_t input_size = 0;

  int *numbers = parse_input(&input_size);
  qsort(numbers, input_size, sizeof(int), cmp_nums);

  size_t unique_count = count_single_values(numbers, input_size);
  Node *stacked = malloc(sizeof(Node) * unique_count);
  if (stacked == NULL) {
    perror("malloc");
    free(numbers);
    return EXIT_FAILURE;
  }

  size_t node_count = 0;
  for (int i = 0; i < input_size;) {
    int j = i + 1;
    while (j < input_size && numbers[j] == numbers[j - 1]) {
      j++;
    }
    stacked[node_count++] = (Node){.value = numbers[i], .count = j - i};
    i = j;
  }
  free(numbers);

  qsort(stacked, unique_count, sizeof(Node), cmp_nodes);

  long long mul = 1;
  for (int i = 0; i < 3; i++)
    mul *= stacked[i].value;

  free(stacked);
  printf("%lld", mul);
}
