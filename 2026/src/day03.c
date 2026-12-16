#include "utils.h"
#include <stdio.h>

#define TREE '#'

int is_square(char *input, const int curr, const int n_offset,
              const int m_offset) {
  return input[curr] == input[curr + n_offset] &&
         input[curr] == input[curr + m_offset] &&
         input[curr] == input[curr + m_offset + n_offset] &&
         input[curr] == TREE;
}

int main() {
  char *input = read_file("./inputs/day03.txt", NULL);
  size_t N = 0;
  while (input[N] != '\n') {
    N++;
  }

  unsigned int count = 0;

  for (size_t offset = 1; offset < N; offset++) {
    for (size_t pad = 0; pad < N - offset; pad++) {
      for (size_t i = 0; i < N - offset; i++) {
        count += is_square(input, i + pad * (N + 1), offset, (N + 1) * offset);
      }
    }
  }

  printf("There are %u tree spots\n", count);
}
