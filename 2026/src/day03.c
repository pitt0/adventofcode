#include "utils.h"
#include <stdio.h>
#include <stdlib.h>

#define TREE '#'

int is_square(const char *input, int curr, int n_offset, int m_offset) {
  const char *p = input + curr;
  return p[0] == TREE && p[m_offset] == TREE && p[n_offset] == TREE &&
         p[n_offset + m_offset] == TREE;
}

int main() {
  char *input = read_file("./inputs/day03.txt", NULL);
  size_t N = 0;
  while (input[N] != '\n') {
    N++;
  }

  unsigned int count = 0, y_offset;
  size_t vert_pad;

  for (size_t i = 0; i < N - 1; i++) {
    for (size_t x_offset = 1; i + x_offset < N; x_offset++) {
      y_offset = (N + 1) * x_offset;
      for (size_t pad = 0; pad < N - x_offset; pad++) {
        vert_pad = pad * (N + 1);
        count += is_square(input, i + vert_pad, x_offset, y_offset);
      }
    }
  }

  printf("There are %u tree spots\n", count);
  free(input);
}
