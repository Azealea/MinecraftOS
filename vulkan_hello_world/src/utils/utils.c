#include "utils/utils.h"

#include <stdint.h>
#include <stdlib.h>

char* read_file(const char* path, size_t* size)
{
    FILE* f = fopen(path, "rb");
    ASSERT(f, "Couldn't open file %s", path);

    fseek(f, 0, SEEK_END);
    size_t len = ftell(f);
    fseek(f, 0, SEEK_SET);

    char* buf = malloc(len + 1);
    ASSERT(buf && fread(buf, 1, len, f) == len, "Couldn't read file %s", path);
    buf[len] = '\0';
    fclose(f);

    *size = len;
    return buf;
}

uint32_t clamp(uint32_t value, uint32_t min, uint32_t max)
{
    if (value < min)
    {
        return min;
    }
    else if (value > max)
    {
        return max;
    }
    return value;
}
