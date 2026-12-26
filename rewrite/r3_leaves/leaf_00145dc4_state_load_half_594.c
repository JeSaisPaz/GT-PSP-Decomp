/* GT PSP EBOOT 0x00145dc4 - store (float) owner+0x58E into +0x594 and clear +0x598. */
#include "r3_leaves.h"

void leaf_00145dc4_state_load_half_594(R3CarHolder *self)
{
  R3CarPhysics *owner = GT_LOAD_P(R3CarPhysics, self->car);
  s32 value = (s32) owner->half_58E;
  owner->field_598 = 0u;
  owner->value_594 = gt_fpu_cvt_s_w(value);
}

