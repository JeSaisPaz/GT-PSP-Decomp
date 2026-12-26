/* GT PSP EBOOT 0x00146520 - sum the four wheel table contributions. */
#include "r3_batch.h"

float leaf_00146520_wheel_slip_total(R3CarHolder *self)
{
  R3CarSpec *spec = GT_LOAD_P(R3CarSpec, self->spec);
  float total = 0.0f;
  u32 slot;
  for (slot = 0u; slot < 4u; ++slot)
  {
    R3WheelState *entry = r3_fn_00151300(self, slot);
    u32 index = (u32) entry->kind_E9;
    R3TyreSlot *values = r3_fn_0013e68c(spec, (s32) slot, (s32) index);
    total = gt_fpu_add(total, gt_fpu_mul(values->values_08[index], values->base_00));
  }

  return total;
}

