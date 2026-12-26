/* GT PSP EBOOT 0x002e0688 - leaf helper */
#include "gen_bulk2_2c_d.h"

void gen_2c_d_002e0688(GenObj_2c_d_arg0_296f22 *value, u32 value2, s32 value3, s32 value4, u32 value5, u32 value6, s32 value7)
{
  GenFrame_002e0688 frame;
  frame.f_48 = gen_arrs32_004dbcc4[value3];
  if ((-1) < frame.f_48)
  {
    if (((value3 == 0x10) || (value3 == 0x18)) || ((value3 == 0x20) || (value3 == 0x28)))
    {
      value4 = gen_arrs32_004dbcc4[value4];
    }
    frame.f_50 = 0xc;
    frame.f_4c = value2;
    frame.f_44 = value4;
    frame.f_40 = gen_callee2_002e0120(gen_data_004b212c, value, value5);
    frame.f_3c = value6;
    if (value7 == 0)
    {
      gen_callee4_002e45e8((s32) value->f_1a, &frame.f_50, 0, 0, value5, value6, (u32) value7, (u32) value3);
    }
    else
    {
      gen_callee4_002e0568(value, &frame.f_50, 0, 0, value5, value6, (u32) value7, (u32) value3);
    }
  }
  return;
}
