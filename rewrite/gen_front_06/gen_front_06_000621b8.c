/* GT PSP EBOOT 0x000621b8 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_000621b8(void *value, u32 value2, u32 value3, void *value4, s32 value5, u8 *object6)
{
  GenFrame_000621b8 frame;
  void *handle;
  u8 *handle2;
  s32 offset;
  gen_callee_e5cf48_00332018(value, 0, value2);
  gen_callee_a875ed_003304e0(gen_arru8_004dedcc);
  handle = gen_callee_64667e_000626e8();
  handle = gen_callee_ab442b_00062830(value3, value, handle);
  handle = gen_callee_f1dac1_000a2ab4(value4, handle);
  gen_callee_03ee26_00093b8c(frame.f_50);
  gen_callee_58f1ca_00093574(frame.f_50, 0xffffffff);
  offset = 0;
  do
  {
    handle2 = object6;
    if (value5 <= offset)
    {
      handle2 = frame.f_50;
    }
    offset = offset + 1;
    handle = gen_callee_91c5f5_000935d0(handle2, handle);
    object6 = ((void *) object6) + 0x30;
  }
  while (offset != 2);
  gen_callee_bdf83c_0033057c(gen_arru8_004dedcc);
  gen_callee_dce70a_000938b4(frame.f_50);
  return;
}
