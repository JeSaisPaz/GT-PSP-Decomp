/* GT PSP EBOOT 0x002e0518 - leaf helper */
#include "gen_bulk2_2c_d.h"

void gen_2c_d_002e0518(GenObj_2c_d_arg0_ebfebc *value, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, u32 value7, u32 value8)
{
  GenFrame_002e0518 frame;
  frame.f_50 = 4;
  frame.f_48 = (s32) GT_LOAD_P(GenObj_2c_d_GenObjNest_002e0518_1, value->f_24)->f_0;
  frame.f_4c = value2;
  frame.f_44 = value3;
  frame.f_40 = value4;
  frame.f_3c = value5;
  frame.f_38 = value6;
  frame.f_34 = value7;
  frame.f_30 = value8;
  gen_callee_002e45e8((s32) value->f_1a, &frame.f_50);
  return;
}
