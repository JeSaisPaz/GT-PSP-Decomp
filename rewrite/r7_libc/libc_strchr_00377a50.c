/* GT PSP EBOOT 0x00377a50 - find the first byte equal to a character */
#include "r7_libc.h"

const u8 *libc_strchr_00377a50(const u8 *s, u32 c)
{
    u8 target;

    target = (u8)c;
    while (*s != 0) {
        if (*s == target)
            return s;
        s++;
    }
    if (target == 0)
        return s;
    return 0;
}
