/* GT PSP EBOOT 0x001c91f0 - select float +0x148 when selector at +0x120 is set, else +0x144. */
#include "c2r3_leaf.h"
float r3leaf_001c91f0_selector_148(R3H171PairObj *obj)
{
    return obj->selector_120 != 0u ? obj->value_148 : obj->value_144;
}
