/* GT PSP EBOOT 0x00377b6c - copy a NUL-terminated byte string */
#include "r7_libc.h"

u8 *libc_strcpy_00377b6c(u8 *dst, const u8 *src)
{
    u8 ch;

    u8 *result = dst;

    do {
        ch = *src;
        src++;
        *dst = ch;
        dst++;
    } while (ch != 0);
    return result;
}
