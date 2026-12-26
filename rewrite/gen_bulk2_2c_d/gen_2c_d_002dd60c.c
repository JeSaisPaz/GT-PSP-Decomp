/* GT PSP EBOOT 0x002dd60c - leaf helper */
#include "gen_bulk2_2c_d.h"
#include "../include/gt_fpu.h"

void gen_2c_d_002dd60c(float fvalue, float value2_f, u32 value3)
{
  u32 value2 = gt_fpu_bits(value2_f);
  GenFrame_002dd60c frame;
  s32 offset;
  u32 result;
  float fvalue2;
  gen_callee_002e7808();
  offset = (s32) ((u8 *) __builtin_alloca(((gen_data_0053c69c * 4) + 0xfU) & 0xfffffff0) - (u8 *) frame.f_30);
  result = gen_callee_002da4ac(frame.f_30 + offset, value3, 0);
  gen_callee_002e782c();
  if ((gen_data_004b20e8 <= fvalue) || ((fvalue2 = gen_data_004b20ec, (gen_data_004b20ec <= fvalue) && ((fvalue2 = fvalue, gen_data_004b20e8 <= fvalue)))))
  {
    fvalue2 = gen_data_004b20e8;
  }
  gen_callee_002dcf64(gt_fpu_from_bits(value2), frame.f_30 + offset, result, (s32) (fvalue2 * gen_data_004b20f0));
  return;
}
