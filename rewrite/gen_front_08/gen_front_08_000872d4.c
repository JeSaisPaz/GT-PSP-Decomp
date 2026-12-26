/* GT PSP EBOOT 0x000872d4 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_000872d4(GenObj_front_08_arg0_3bbd2b *value, u32 value2, u32 value3, void *value4)
{
  GenFrame_000872d4 frame;
  void *handle;
  frame.f_b0[0] = 0x1e;
  frame.f_a8 = value2;
  frame.f_a4 = value3;
  handle = gen_callee_0c0786_0035e344(0x30);
  gen_callee_b39473_00093b8c(handle);
  gen_callee_d7192c_000932bc(handle, value4);
  GT_STORE_P(frame.f_a0 , handle);
  gen_callee_35bbb8_0008f6a4(GT_LOAD_P(void, value->f_18), frame.f_b0);
  if (handle != 0)
  {
    gen_callee_f78ab7_000938b4(handle);
    gen_callee_b738e8_00360654(handle);
  }
  return;
}
