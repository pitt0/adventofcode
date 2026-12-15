#include "utils.h"

#include <stdio.h>
#include <stdlib.h>

static long _file_size(FILE *fp) {
  if (fseek(fp, 0, SEEK_END) != 0) {
    perror("fseek");
    return -1;
  }

  const long size = ftell(fp);
  if (size < 0) {
    perror("ftell");
    return -1;
  }
  rewind(fp);
  return size;
}

char *read_file(const char *path, size_t *out_len) {
  FILE *fp = fopen(path, "r");
  if (fp == NULL) {
    perror("fopen");
    return NULL;
  }

  const long size = _file_size(fp);
  if (size < 0) {
    fclose(fp);
    return NULL;
  }

  // sizeof(char) is always 1
  char *input = malloc((size_t)size + 1);
  if (input == NULL) {
    fclose(fp);
    perror("malloc");
    return NULL;
  }
  // sizeof(char) is 1
  size_t read_bytes = fread(input, 1, (size_t)size, fp);
  if (read_bytes != (size_t)size) {
    fclose(fp);
    free(input);
    fprintf(stderr, "Error: short read on %s", path);
    return NULL;
  }

  // null termination to sanitize
  input[size] = '\0';

  fclose(fp);
  if (out_len)
    *out_len = (size_t)size;

  return input;
}
