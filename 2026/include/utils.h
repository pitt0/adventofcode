#ifndef UTILS_H
#define UTILS_H

#include <stddef.h>

// Reads an entire file into a malloc'd, null-terminated string.
// Caller must free() the returned buffer. Returns NULL on error.
char *read_file(const char *path, size_t *out_len);

#endif
