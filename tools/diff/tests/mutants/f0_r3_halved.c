/* GT PSP EBOOT 0x001735D8 - word at +0x1B0 (unsigned conversion) over 60. */
#include "../../../../rewrite/r3_misc/r3_misc.h"

float misc_001735d8_halved_over_60(R3UpdateContext *self)
{
  u32 raw = self->count_1B0;
  u32 shifted = raw >> 1;
  u32 halved = (raw & 1u) | shifted;
  float as_float = gt_fpu_cvt_s_w((s32) raw);
  if (((s32) raw) < 0)
  {
    as_float = gt_fpu_cvt_s_w((s32) halved);
    as_float = gt_fpu_add(as_float, as_float);
  }
  return gt_fpu_add(gt_fpu_div(as_float, 60.0f), 1.0f);
}

