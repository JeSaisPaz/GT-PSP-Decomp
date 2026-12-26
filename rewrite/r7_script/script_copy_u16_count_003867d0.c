/* GT PSP EBOOT 0x003867d0 - copy a count of halfwords */
#include "r7_script.h"

void script_copy_u16_count_003867d0(u16 *dest, s32 count, const u16 *value)
{
    s32 i;

    for (i = 0; i != count; i++) {
        if (dest != 0)
            *dest = *value;
        dest++;
    }
}
