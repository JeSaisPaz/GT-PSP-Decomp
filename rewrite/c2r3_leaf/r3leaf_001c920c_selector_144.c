/* GT PSP EBOOT 0x001c920c - select float +0x144 when selector at +0x120 is set, else +0x148. */
#include "c2r3_leaf.h"
float r3leaf_001c920c_selector_144(R3H171PairObj *obj)
{
    return obj->selector_120 != 0u ? obj->value_144 : obj->value_148;
}
