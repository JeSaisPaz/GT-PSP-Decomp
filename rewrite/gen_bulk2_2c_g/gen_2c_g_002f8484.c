/* GT PSP EBOOT 0x002f8484 - leaf helper */
#include "gen_bulk2_2c_g.h"
#include "../include/gt_fpu.h"

void gen_2c_g_002f8484(float fvalue, float fvalue2, float fvalue3, float fvalue4, float value5_f, float value6_f, float value7_f, float value8_f, GenObj_2c_g_arg8_2d76e5 *object9)
{
  u32 value5 = gt_fpu_bits(value5_f);
  u32 value6 = gt_fpu_bits(value6_f);
  u32 value7 = gt_fpu_bits(value7_f);
  u32 value8 = gt_fpu_bits(value8_f);
  gen_callee_002f7f3c();
  GT_LOAD_FN(GenVfn_002f8484_1, GT_LOAD_P(GenVt_002f8484_object9, object9->f_0)->f_18)(object9);
  gen_callee_00356838(gt_fpu_from_bits(value5), gt_fpu_from_bits(value6), gt_fpu_from_bits(value7), gt_fpu_from_bits(value8));
  fvalue2 = ((float) object9->f_1c) * fvalue2;
  fvalue = ((float) object9->f_18) * fvalue;
  gen_callee_003517b0(fvalue, fvalue2, fvalue + (((float) object9->f_18) * fvalue3), fvalue2 + (((float) object9->f_1c) * fvalue4));
  return;
}
