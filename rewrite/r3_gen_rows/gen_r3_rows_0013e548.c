/* GT PSP EBOOT 0x0013e548 - decay tyre-slot slip values by computed grip factor. */
#include "r3_gen_rows.h"
#include "../include/gt_fpu.h"

void gen_r3_rows_0013e548(R3CarSpec *spec, s32 mode)
{
  s32 offset = 0;
  s32 end = 3;
  if (mode != 0)
  {
    offset = 3;
    end = 6;
    if (mode != 1)
    {
      offset = 0;
    }
  }
  for (; offset != end; ++offset)
  {
    R3TyreSlot *slot = &spec->slots_4A8[offset];
    if (slot->base_00 != 0.0f)
    {
      s32 row = offset / 3;
      float progress = (row == 0) ? spec->value_13D0 : spec->value_13D4;
      u32 result = gt_fpu_bits(gen_callee_00142c58(
          gt_fpu_add(gt_fpu_mul(progress, 0.5f), spec->rows_36C[row].value_38),
          spec,
          row * 2));
      float old_base = slot->base_00;
      float factor = gen_callee_001427ac(gt_fpu_from_bits(result), &slot->values_08[135]);
      slot->base_00 = gt_fpu_mul(old_base, factor);
    }
  }
  spec->byte_13E2 = 0;
  if (spec->slots_4A8[0].values_08[0] != spec->slots_4A8[3].values_08[0])
  {
    spec->byte_13E2 = 1;
  }
}
