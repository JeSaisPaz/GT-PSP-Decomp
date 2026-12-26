/* GT PSP EBOOT 0x003786bc - compare two byte strings up to a byte count */
#include "r7_libc.h"

s32 libc_strncmp_003786bc(const u8 *a, const u8 *b, u32 count)
{
    u8 ca;
    u8 cb;

    while (count != 0) {
        ca = *a;
        cb = *b;
        if (ca != cb)
            return (s32)ca - (s32)cb;
        if (ca == 0)
            return 0;
        a++;
        b++;
        count--;
    }
    return 0;
}
