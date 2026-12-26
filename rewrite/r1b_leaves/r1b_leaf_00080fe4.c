/* GT PSP EBOOT 0x00080fe4 - reset float at +0x170 to 1.0f */
#include "r1b_leaves.h"

float r1b_float170_reset_00080fe4(R1bFloat170 *self)
{
    self->value = 1.0f;
    return 1.0f;
}
