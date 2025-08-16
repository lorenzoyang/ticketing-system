#include "utils.h"

bool read_line(char *buf, size_t size)
{
    if (fgets(buf, (int)size, stdin) == NULL)
        return false;
    size_t len = strlen(buf);
    if (len > 0 && buf[len - 1] == '\n')
        buf[len - 1] = '\0';
    return true;
}

void trim_whitespace(char *s)
{
    if (!s)
        return;
    char *p = s;
    while (*p && isspace((unsigned char)*p))
        p++;
    size_t len = strlen(p);
    while (len > 0 && isspace((unsigned char)p[len - 1]))
        len--;
    memmove(s, p, len);
    s[len] = '\0';
}

const char *load_result_to_string(LoadResult result)
{
    switch (result)
    {
    case LOAD_SUCCESS:
        return "Success";
    case LOAD_ERROR_FILE_NOT_FOUND:
        return "File not found";
    case LOAD_ERROR_MEMORY:
        return "Memory allocation error";
    case LOAD_ERROR_INVALID_PARAMS:
        return "Invalid parameters";
    case LOAD_ERROR_NO_DATA:
        return "No valid data found";
    default:
        return "Unknown error";
    }
}
