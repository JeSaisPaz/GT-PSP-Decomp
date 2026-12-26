/* GT PSP EBOOT 0x00143B50 - integrate a rate into car byte +0x77D clamped to -100..100. */
#include "r3_batch.h"

void batch_00143b50_update_byte_77d(float x, R3CarHolder *self)
{
  R3CarPhysics *object = GT_LOAD_P(R3CarPhysics, self->car);
  s32 value = ((s32) object->byte_77D) + gt_fpu_trunc_w(gt_fpu_mul(r3b_data_004eeec0, x));
  u8 result = 100u;
  if (value < 101)
  {
    result = (u8) ((s8) (-100));
    if ((-101) < value)
      result = (u8) value;
  }
  object->byte_77D = (s8) result;
}


