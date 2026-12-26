/* GT PSP EBOOT 0x0031F7A0 - end of the current path component: first '/' or NUL. */
#include "gtvol.h"

const char *path_component_end(const char *p)
{
    while (*p != '\0' && *p != '/')
        p++;
    return p;
}
