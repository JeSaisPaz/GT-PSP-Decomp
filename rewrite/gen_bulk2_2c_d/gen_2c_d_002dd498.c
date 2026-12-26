/* GT PSP EBOOT 0x002dd498 - leaf helper */
#include "gen_bulk2_2c_d.h"
#include "../include/gt_fpu.h"

void gen_2c_d_002dd498(float fvalue, float value2_f, u32 value3, u32 value4, u32 value5, u32 value6, u32 value7, u32 value8, u32 value9, u32 value10)
{
  u32 value2 = gt_fpu_bits(value2_f);
  GenFrame_002dd498 frame;
  float fvalue2;
  frame.f_1c = value4;
  frame.f_18 = value5;
  frame.f_14 = value6;
  frame.f_10 = value7;
  frame.f_c = value8;
  frame.f_8 = value9;
  frame.f_4 = value10;
  gen_callee_003333ec(frame.f_440, value3, &frame.f_1c);
  if ((gen_data_004b20dc <= fvalue) || ((fvalue2 = gen_data_004b20e0, (gen_data_004b20e0 <= fvalue) && ((fvalue2 = fvalue, gen_data_004b20dc <= fvalue)))))
  {
    fvalue2 = gen_data_004b20dc;
  }
  gen_callee_002dd280(gt_fpu_from_bits(value2), frame.f_440, (s32) (fvalue2 * gen_data_004b20e4));
  return;
}
