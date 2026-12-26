/* GT PSP EBOOT 0x000622a8 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_000622a8(void *value, u32 value2, u32 value3)
{
  GenFrame_000622a8 frame;
  void *handle;
  s32 offset;
  gen_callee_e5cf48_00332018(value, 0, value2);
  gen_callee_a875ed_003304e0(gen_arru8_004dedcc);
  handle = gen_callee_64667e_000626e8();
  handle = gen_callee_ab442b_00062830(value3, value, handle);
  gen_callee_282950_000a39ac(frame.f_60, 0);
  handle = gen_callee_0d4298_000a2ab4(frame.f_60, handle);
  gen_callee_03ee26_00093b8c(frame.f_58);
  gen_callee_58f1ca_00093574(frame.f_58, 0xffffffff);
  offset = 2;
  do
  {
    handle = gen_callee_91c5f5_000935d0(frame.f_58, handle);
    offset = offset + (-1);
  }
  while (offset != 0);
  gen_callee_bdf83c_0033057c(gen_arru8_004dedcc);
  gen_callee_dce70a_000938b4(frame.f_58);
  gen_callee_7ab1f8_000a3548(frame.f_60);
  return;
}
