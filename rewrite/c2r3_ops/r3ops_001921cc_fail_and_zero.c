/* GT PSP EBOOT 0x001921cc - return all-ones and clear the word at +0x20. */
#include "c2r3_ops.h"
u32 r3ops_001921cc_fail_and_zero(R3SimpleFlag *obj)
{
    obj->cleared_word = 0u;
    return 0xffffffffu;
}
