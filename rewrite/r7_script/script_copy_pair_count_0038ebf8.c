/* GT PSP EBOOT 0x0038ebf8 - copy a count of 8-byte records */
#include "r7_script.h"

void script_copy_pair_count_0038ebf8(R7ScriptU32Pair *dest, s32 count, const R7ScriptU32Pair *value)
{
    s32 i;
    u32 second;

    for (i = 0; i != count; i++) {
        if (dest != 0) {
            second = value->second;
            dest->first = value->first;
            dest->second = second;
        }
        dest++;
    }
}
