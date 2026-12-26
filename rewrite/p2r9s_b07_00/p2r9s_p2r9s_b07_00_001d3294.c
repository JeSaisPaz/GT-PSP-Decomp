/* GT PSP EBOOT 0x001d3294 - evaluate a curve at t: easing-table entry (t, 0, 1, f_18, f_1c) */
#include "p2r9s_b07_00.h"

typedef float (*EaseFn_001d3294)(float, float, float, float, float, u32);

float p2r9s_p2r9s_b07_00_001d3294(float t, Arg1Object_46206f *value2)
{
  /* table rows are 12 bytes; word 0 is the easing function */
  return GT_LOAD_FN(EaseFn_001d3294, gen_tbl_004da8cc[value2->s32_4 * 3])(t, 0.0f, 1.0f, gt_fpu_from_bits(value2->u32_18), gt_fpu_from_bits(value2->u32_1c), gt_u32_from_ptr(value2));
}
