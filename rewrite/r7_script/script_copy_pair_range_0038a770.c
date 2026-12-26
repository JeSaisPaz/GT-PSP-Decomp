/* GT PSP EBOOT 0x0038a770 - copy 8-byte records across a range */
#include "r7_script.h"

R7ScriptU32Pair *script_copy_pair_range_0038a770(R7ScriptU32Pair *first, R7ScriptU32Pair *end, R7ScriptU32Pair *dest)
{
    u32 second;

    while (first != end) {
        if (dest != 0) {
            second = first->second;
            dest->first = first->first;
            dest->second = second;
        }
        dest++;
        first++;
    }
    return dest;
}
