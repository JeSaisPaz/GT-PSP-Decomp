/* GT PSP EBOOT 0x001c9180 - select float +0x15c when selector at +0x120 is set, else +0x158. */
#include "c2r3_leaf.h"
float r3leaf_001c9180_selector_15c(R3H171PairObj *obj)
{
    return obj->selector_120 != 0u ? obj->value_15c : obj->value_158;
}
