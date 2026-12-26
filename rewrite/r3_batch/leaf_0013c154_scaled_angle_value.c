/* GT PSP EBOOT 0x0013C154 - rounded 8x + 0.5 of the car float +0x77C when gear mode is ready. */
#include "r3_batch.h"

u32 leaf_0013c154_scaled_angle_value(const R3CarHolder *self)
{
  u32 result = 0u;
  if (r3_fn_0013aca4(self) != 0u)
  {
    float scale = r3b_bitsf(0x41000000u);
    float bias = r3b_bitsf(0x3F000000u);
    float value = GT_LOAD_P(R3CarPhysics, self->car)->float_77C;
    result = (u32) r3_trunc_f32(gt_fpu_add(gt_fpu_mul(value, scale), bias));
  }
  return result;
}

