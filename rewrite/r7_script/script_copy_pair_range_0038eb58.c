/* GT PSP EBOOT 0x0038eb58 - copy 8-byte records across a range */
#include "r7_script.h"

R7ScriptU32Pair *script_copy_pair_range_0038eb58(R7ScriptU32Pair *first, R7ScriptU32Pair *end, R7ScriptU32Pair *dest)
{
    u32 first_word;

    while (first != end) {
        if (dest != 0) {
            first_word = first->first;
            dest->second = first->second;
            dest->first = first_word;
        }
        dest++;
        first++;
    }
    return dest;
}
