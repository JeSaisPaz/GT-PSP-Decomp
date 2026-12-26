/* GT PSP EBOOT 0x00136854 - build the two n-point curve axes and hand them to the shared builder. */
#include "r3_rows.h"

void leaf_00136854_build_curve_axes(float x, float y, R3CurveAxes_00136854 *out,
                                    const R3CurveSource_00136854 *curve, u32 mirrored)
{
  u32 count = curve->count_01;
  u32 index;
  for (index = 0u; ((s32) index) < ((s32) count); ++index)
  {
    out->x_000[index] = gt_fpu_mul(gt_fpu_cvt_s_w((s32) curve->x_04[index]), x);
    out->y_010[index] = gt_fpu_mul(gt_fpu_cvt_s_w((s32) curve->y_08[index]), y);
  }

  r3_fn_00142734(&out->tail_020[0], count, &out->x_000[0], &out->y_010[0], (mirrored != 0u) ? (2u) : (0u), 0u);
}


