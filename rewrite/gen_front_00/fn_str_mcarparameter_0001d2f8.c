/* GT PSP EBOOT 0x0001d2f8 - leaf helper */
#include "gen_front_00.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_mcarparameter_0001d2f8(u32 value, u32 value2)
{
  GenFrame_0001d2f8 frame;
  void *handle;
  void *handle2;
  s32 state;
  s32 state2;
  gen_callee_000507c4(frame.f_2c, value);
  if (frame.f_2c[0] == 0)
  {
    gen_callee_00257b7c(gen_str_004955dc);
  }
  handle = gen_callee_00050678(frame.f_2c[0]);
  gen_callee_002579ec(frame.f_2c);
  gen_callee_000507c4(&frame.f_30, value2);
  if (frame.f_30 == 0)
  {
    gen_callee_00257b7c(gen_str_004955dc);
  }
  handle2 = gen_callee2_00050678(frame.f_30);
  gen_callee_002579ec(&frame.f_30);
  state = gen_callee_000a3608(handle);
  state2 = gen_callee_000a3608(handle2);
  return (u8) (state < state2);
}
