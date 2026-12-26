/* GT PSP EBOOT 0x001507A0 - set the four wheel +8 values from car and spec terms. */
#include "r3_batch.h"

void leaf_001507a0_update_wheel_pair(R3CarHolder *self)
{
  R3CarPhysics *first = GT_LOAD_P(R3CarPhysics, self->car);
  R3CarSpec *second = GT_LOAD_P(R3CarSpec, self->spec);
  u32 index;
  for (index = 0u; ((s32) index) < 4; ++index)
  {
    R3WheelState *entry = r3_fn_00151300(self, index);
    float value = gt_fpu_mul(first->value_30, second->values_20[2u + (index >> 1)]);
    float term;
    if ((index & 1u) == 0u)
      value = r3b_neg(value);
    entry->value_08 = value;
    term = gt_fpu_mul(first->value_24, second->values_10[index >> 1]);
    if (((s32) index) < 2)
      entry->value_08 = gt_fpu_add(term, entry->value_08);
    else
      entry->value_08 = gt_fpu_sub(entry->value_08, term);
  }

}

