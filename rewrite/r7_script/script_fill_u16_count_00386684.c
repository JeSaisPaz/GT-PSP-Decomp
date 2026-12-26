/* GT PSP EBOOT 0x00386684 - fill halfwords with a repeated value */
#include "r7_script.h"

void script_fill_u16_count_00386684(u16 *dest, s32 count, const u16 *value)
{
    s32 i;

    for (i = 0; i != count; i++) {
        if (dest != 0)
            *dest = *value;
        dest++;
    }
}
