/* GT PSP EBOOT 0x002dd794 - leaf helper */
#include "gen_bulk2_2c_d.h"
#include "../include/gt_fpu.h"

void gen_2c_d_002dd794(float fvalue, float value2_f)
{
  u32 value2 = gt_fpu_bits(value2_f);
  GenFrame_002dd794 frame;
  s32 offset;
  u32 result;
  float fvalue2;
  gen_callee_002e7808();
  offset = (s32) ((u8 *) __builtin_alloca(((gen_data_0053c69c * 4) + 0xfU) & 0xfffffff0) - (u8 *) frame.f_30);
  result = gen_callee_002da2b4(frame.f_30 + offset, 0);
  gen_callee_002e782c();
  if ((gen_data_004b20f4 <= fvalue) || ((fvalue2 = gen_data_004b20f8, (gen_data_004b20f8 <= fvalue) && ((fvalue2 = fvalue, gen_data_004b20f4 <= fvalue)))))
  {
    fvalue2 = gen_data_004b20f4;
  }
  gen_callee_002dcf64(gt_fpu_from_bits(value2), frame.f_30 + offset, result, (s32) (fvalue2 * gen_data_004b20fc));
  return;
}
