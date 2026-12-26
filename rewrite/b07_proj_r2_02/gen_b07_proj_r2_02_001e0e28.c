/* GT PSP EBOOT 0x001e0e28 - leaf helper */
#include "b07_proj_r2_02.h"
float gen_b07_proj_r2_02_001e0e28(Arg0Object_dd0a90 *value)
{
  return GenMulF(value->f32_164, gt_fpu_cvt_s_w((s32) gt_fpu_bits(value->f32_158)));
}
