/* GT PSP EBOOT 0x0013D61C - convert two byte sources into a radian pair of sample arrays and build them. */
#include "r3_rows.h"

void leaf_0013d61c_build_two_axes(void *result, float *first_out, float *second_out,
                                  u32 count, const u8 *first_source, const u8 *second_source)
{
  const float step_first = r3b_bitsf(0x3E8E38E4u);
  const float step_second = r3_rows_data_004da0c0;
  const float degrees = r3b_bitsf(0x3C8EFA35u);
  u32 n = count & 0xFFu;
  u32 index;
  for (index = 0u; index < n; ++index)
  {
    first_out[index] = gt_fpu_mul(gt_fpu_cvt_s_w((s32) first_source[index]), step_first);
    second_out[index] = gt_fpu_mul(gt_fpu_mul(gt_fpu_cvt_s_w((s32) second_source[index]), step_second), degrees);
  }

  r3_fn_00142734(result, n, first_out, second_out, 0u, 0u);
}


