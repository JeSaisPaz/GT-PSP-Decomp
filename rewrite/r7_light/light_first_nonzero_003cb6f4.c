/* GT PSP EBOOT 0x003cb6f4 - select first when nonzero, otherwise fallback (amt911 first_non_zero). */
#include "r7_light.h"

s32 light_first_nonzero_003cb6f4(s32 first, s32 fallback)
{
    if (first != 0)
        fallback = first;
    return fallback;
}
