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