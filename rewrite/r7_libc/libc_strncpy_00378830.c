/* GT PSP EBOOT 0x00378830 - copy a byte string and pad the remaining count */
#include "r7_libc.h"

u8 *libc_strncpy_00378830(u8 *dst, const u8 *src, u32 count)
{
    u8 *result = dst;

    if (count != 0) {
        while (count != 0 && *src != 0) {
            *dst = *src;
            dst++;
            src++;
            count--;
        }
        while (count != 0) {
            *dst = 0;
            dst++;
            count--;
        }
    }
    return result;
}
