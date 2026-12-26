/* GT PSP EBOOT 0x0038c45c - copy dual ref-counted records across a range */
#include "r7_script.h"

R7ScriptDualRef *script_copy_dual_ref_range_0038c45c(R7ScriptDualRef *first, R7ScriptDualRef *end, R7ScriptDualRef *dest)
{
    R7ScriptRefCount *first_ref;
    R7ScriptRefCount *second_ref;

    while (first != end) {
        if (dest != 0) {
            dest->first = first->first;
            first_ref = GT_LOAD_P(R7ScriptRefCount, first->first_ref);
            GT_STORE_P(dest->first_ref , first_ref);
            if (first_ref != 0)
                first_ref->count = first_ref->count + 1;
            dest->third = first->third;
            second_ref = GT_LOAD_P(R7ScriptRefCount, first->second_ref);
            GT_STORE_P(dest->second_ref , second_ref);
            if (second_ref != 0)
                second_ref->count = second_ref->count + 1;
        }
        dest++;
        first++;
    }
    return dest;
}
