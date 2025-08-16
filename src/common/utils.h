#ifndef UTILS_H
#define UTILS_H

#include <stdio.h>
#include <stdbool.h>

// Return codes for loading operations
typedef enum
{
    LOAD_SUCCESS = 0,
    LOAD_ERROR_FILE_NOT_FOUND,
    LOAD_ERROR_MEMORY,
    LOAD_ERROR_INVALID_PARAMS,
    LOAD_ERROR_NO_DATA
} LoadResult;

/* Read a line from stdin into buf, removing trailing newline. Returns 0 on success. */
bool read_line(char *buf, size_t size);

// Helper function to trim whitespace from strings
void trim_whitespace(char *s);

const char *load_result_to_string(LoadResult result);

#endif // UTILS_H