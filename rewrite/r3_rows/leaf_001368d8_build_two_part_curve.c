/* GT PSP EBOOT 0x001368D8 - build a mirrored-first, forward-second curve and hand it to the shared builder. */
#include "r3_rows.h"

void leaf_001368d8_build_two_part_curve(float x, float y, float z, R3CurveAxes_001368d8 *out,
                                        const R3CurveSource_001368d8 *curve, u32 mirrored)
{
  u32 first = curve->first_02;
  u32 second = curve->second_03;
  u32 index;
  for (index = 0u; ((s32) index) < ((s32) first); ++index)
  {
    u32 back = (first - 1u) - index;
    float neg_x = r3b_neg(gt_fpu_cvt_s_w((s32) curve->xback_0C[(s32) back]));
    out->x_02C[index] = gt_fpu_mul(x, neg_x);
    out->y_04C[index] = gt_fpu_mul(gt_fpu_cvt_s_w((s32) curve->yback_10[(s32) back]), y);
  }

  for (index = 0u; ((s32) index) < ((s32) second); ++index)
  {
    out->x_02C[first + index] = gt_fpu_mul(gt_fpu_cvt_s_w((s32) curve->xfwd_14[index]), x);
    out->y_04C[first + index] = gt_fpu_mul(gt_fpu_cvt_s_w((s32) curve->zfwd_18[index]), z);
  }

  r3_fn_00142734(&out->tail_06C[0], first + second, &out->x_02C[0], &out->y_04C[0], (mirrored != 0u) ? (2u) : (0u), 0u);
}


