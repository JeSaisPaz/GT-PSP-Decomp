/* GT PSP EBOOT 0x0014c3e0 - blend owner's +0x750/+0x754 pair toward +0x534/+0x538. */
#include "r3_leaves.h"

void leaf_0014c3e0_blend_pair_750(R3LeafOwner *self)
{
  R3CarPhysics *object = GT_LOAD_P(R3CarPhysics, self->owner);
  const float k1 = r3_hot_data_004da098.y_04;
  const float k2 = r3_hot_data_004da098.x_00;
  float x = gt_fpu_add(r3_mul(object->throttle_534, k1), r3_mul(object->value_750, gt_fpu_sub(1.0f, k1)));
  float y;
  object->value_750 = x;
  y = gt_fpu_add(r3_mul(object->field_538, k2), r3_mul(object->value_754, gt_fpu_sub(1.0f, k2)));
  object->value_754 = y;
}

