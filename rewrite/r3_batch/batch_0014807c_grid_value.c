/* GT PSP EBOOT 0x0014807C - piecewise grid value for a signed level and row index. */
#include "r3_batch.h"

float batch_0014807c_grid_value(R3GridObject *self, s32 level_in, u32 index)
{
  s32 level = (s32) ((s16) level_in);
  s32 limit = (s32) self->limit_D4[index];
  float scaled = gt_fpu_cvt_s_w(level);
  s32 mode = (s32) self->mode_D8[index];
  if (level < limit)
  {
    if (mode == 1)
    {
      return gt_fpu_mul(scaled, gt_fpu_mul(scaled, self->peak_F4[index]));
    }
    if (mode == 0)
    {
      float shifted = gt_fpu_cvt_s_w(level - limit);
      return gt_fpu_sub(self->weight_E4[index], gt_fpu_mul(shifted, gt_fpu_mul(shifted, self->peak_F4[index])));
    }
    if (mode != 2)
      return 0.0f;
    return gt_fpu_div(gt_fpu_mul(self->weight_E4[index], scaled), gt_fpu_cvt_s_w(limit));
  }
  if (level < (limit + (limit * 2)))
  {
    float shifted = gt_fpu_cvt_s_w(level - limit);
    return gt_fpu_add(self->weight_E4[index], gt_fpu_mul(gt_fpu_mul(shifted, gt_fpu_mul(shifted, self->peak_F4[index])), -0.25f));
  }
  return 0.0f;
}


