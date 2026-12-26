/* GT PSP EBOOT 0x0038e974 - fill a range of 8-byte records with one record */
#include "r7_script.h"

void script_fill_pair_range_0038e974(R7ScriptU32Pair *first, R7ScriptU32Pair *end, const R7ScriptU32Pair *value)
{
    u32 second;

    while (end != first) {
        second = value->second;
        first->first = value->first;
        first->second = second;
        first++;
    }
}
