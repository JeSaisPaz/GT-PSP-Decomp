/* GT PSP EBOOT 0x001c919c - select float +0x158 when selector at +0x120 is set, else +0x15c. */
#include "c2r3_leaf.h"
float r3leaf_001c919c_selector_158(R3H171PairObj *obj)
{
    return obj->selector_120 != 0u ? obj->value_158 : obj->value_15c;
}
