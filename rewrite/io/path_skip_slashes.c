/* GT PSP EBOOT 0x0031F778 - skip a run of '/' separators. */
#include "gtvol.h"

const char *path_skip_slashes(const char *p)
{
    while (*p == '/')
        p++;
    return p;
}
