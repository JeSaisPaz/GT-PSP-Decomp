/* GT PSP EBOOT 0x0021f8a8 - leaf helper */
#include "gen_save_21.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_21_0021f8a8(GenObj_save_21_arg0_aac720 *value)
{
  if (value->f_5c != 0)
  {
    gen_callee_caa028_002b772c(gt_fpu_from_bits(gt_u32_from_ptr(GT_LOAD_P(void, value->f_74))), value->f_5c);
    gen_callee_487b14_fix725f35_002b76d4(gt_fpu_from_bits(gt_u32_from_ptr(GT_LOAD_P(void, value->f_78))), value->f_7c, GT_LOAD_P(void, value->f_5c_ptr));
    gen_callee_0b516b_002b76a4(GT_LOAD_P(void, value->f_5c_ptr), (s32) value->f_70);
  }
  if (value->f_60 == 0)
  {
    return;
  }
  gen_callee_caa028_002b772c(gt_fpu_from_bits(gt_u32_from_ptr(GT_LOAD_P(void, value->f_80))), value->f_60);
  gen_callee_487b14_fix725f35_002b76d4(gt_fpu_from_bits(gt_u32_from_ptr(GT_LOAD_P(void, value->f_84))), value->f_88, GT_LOAD_P(void, value->f_60_ptr));
  gen_callee_0b516b_002b76a4(GT_LOAD_P(void, value->f_60_ptr), (s32) value->f_70);
  return;
}
