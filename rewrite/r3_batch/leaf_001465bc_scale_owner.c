/* GT PSP EBOOT 0x001465BC - store the owner scale (0x6DC * 0x6F8 * 4 / wheel total) at car +0x6C0. */
#include "r3_batch.h"

void leaf_001465bc_scale_owner(R3CarHolder *self)
{
  R3CarPhysics *owner = GT_LOAD_P(R3CarPhysics, self->car);
  float total = r3_fn_00146520(self);
  float value = gt_fpu_div(gt_fpu_mul(gt_fpu_mul(owner->value_6DC, owner->value_6F8), 4.0f), total);
  owner->float_6C0 = value;
}

