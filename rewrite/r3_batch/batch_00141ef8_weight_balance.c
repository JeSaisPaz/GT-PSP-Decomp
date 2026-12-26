/* GT PSP EBOOT 0x00141EF8 - balance minus weight (mode 0), weight (1), or balance. */
#include "r3_batch.h"

float batch_00141ef8_weight_balance(R3CarHolder *self, s32 mode)
{
  const R3CarPhysics *object = GT_LOAD_P(R3CarPhysics, self->car);
  if (mode == 0)
    return gt_fpu_sub(object->float_724, object->float_728);
  if (mode == 1)
    return object->float_728;
  return object->float_724;
}

