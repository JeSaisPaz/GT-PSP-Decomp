/* GT PSP EBOOT 0x00163538 - clamp the float value to 0..1 and store at allowed +0xC8. */
#include "r3_leaves.h"

void leaf_00163538_store_clamped_c8(float x, R3LeafAllowed *self)
{
    if (x < 0.0f)
        x = 0.0f;
    else if (1.0f < x)
        x = 1.0f;
    self->f_c8 = x;
}
