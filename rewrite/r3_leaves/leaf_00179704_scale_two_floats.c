/* GT PSP EBOOT 0x00179704 - scale four transform floats at +0x14/+0x18 by sx and +0x20/+0x24 by sy. */
#include "r3_leaves.h"

void leaf_00179704_scale_two_floats(float sx, float sy, R3MTransform *m)
{
    m->value_14 = r3_mul(sx, m->value_14);
    m->value_24 = r3_mul(sy, m->value_24);
    m->value_20 = r3_mul(sy, m->value_20);
    m->value_18 = r3_mul(sx, m->value_18);
}
