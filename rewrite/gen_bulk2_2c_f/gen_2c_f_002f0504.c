/* GT PSP EBOOT 0x002f0504 - leaf helper */
#include "gen_bulk2_2c_f.h"
#include "../include/gt_fpu.h"

void gen_2c_f_002f0504(GenObj_2c_f_arg0_0849d8 *value, GenObj_2c_f_arg1_f978e0 *object2)
{
  float fvalue;
  u32 result;
  u32 result2;
  fvalue = (float) gen_callee_00361f0c(1.0f / object2->f_14);
  value->f_4 = fvalue * 114.59155f;
  value->f_10 = object2->f_14 / object2->f_0;
  result = gt_fpu_bits(gen_callee_002f09b4(object2));
  value->f_8 = result;
  result2 = gt_fpu_bits(gen_callee_002f09d0(object2));
  value->f_c = result2;
  return;
}
