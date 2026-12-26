/* GT PSP EBOOT 0x002d49ec - copy at most count-1 characters of a string, then terminate. */
#include "r6_scene.h"

void r6_scene_str_copy(char *dst, const char *src, s32 count)
{
    s32 i = 0;
    char c = src[0];

    if (c != 0 && count - 1 > 0) {
        dst[0] = c;
        for (;;) {
            src++;
            i++;
            dst++;
            c = src[0];
            if (c == 0 || i >= count - 1)
                break;
            dst[0] = c;
        }
    }
    dst[0] = 0;
}
