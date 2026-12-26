/* GT PSP EBOOT 0x003775d8 - leaf helper */
#include "gen_bulk2_33_i.h"

s32 gen_33_i_003775d8(u32 value, void *value2, u32 value3, u32 value4, u32 value5, u32 value6, u32 value7, u32 value8)
{
  GenFrame_003775d8 frame;
  void *handle;
  frame.f_80 = 4;
  frame.f_8c = value;
  frame.f_7c = value;
  frame.f_18 = value3;
  frame.f_14 = value4;
  frame.f_10 = value5;
  frame.f_c = value6;
  frame.f_8 = value7;
  frame.f_4 = value8;
  frame.f_88 = gen_callee2_00331f60(gt_ptr_from_u32(value));
  GT_STORE_P(frame.f_6c , gen_code_003775d0);
  frame.f_5c = 0;
  frame.f_48 = 0;
  frame.f_78 = frame.f_88;
  handle = gen_callee_003756c4();
  return gen_callee_0037b220(handle, &frame.f_8c, value2, &frame.f_18);
}
