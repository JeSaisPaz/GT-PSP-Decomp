/* GT PSP EBOOT 0x00377660 - leaf helper */
#include "gen_bulk2_33_i.h"

s32 gen_33_i_00377660(u32 value, void *value2, void *value3, u32 value4, u32 value5, u32 value6, u32 value7, u32 value8)
{
  GenFrame_00377660 frame;
  frame.f_80 = 4;
  GT_STORE_P(frame.f_8c , value2);
  GT_STORE_P(frame.f_7c , value2);
  frame.f_14 = value4;
  frame.f_10 = value5;
  frame.f_c = value6;
  frame.f_8 = value7;
  frame.f_4 = value8;
  frame.f_88 = gen_callee3_00331f60(value2);
  GT_STORE_P(frame.f_6c , gen_code_003775d0);
  frame.f_5c = 0;
  frame.f_48 = 0;
  frame.f_78 = frame.f_88;
  return gen_callee2_0037b220(value, &frame.f_8c, value3, &frame.f_14);
}
