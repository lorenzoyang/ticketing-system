#ifndef UTILS_H
#define UTILS_H

#include <stdio.h>
#include <stdbool.h>

/* Read a line from stdin into buf, removing trailing newline. Returns 0 on success. */
bool read_line(char *buf, size_t size);

#endif // UTILS_H