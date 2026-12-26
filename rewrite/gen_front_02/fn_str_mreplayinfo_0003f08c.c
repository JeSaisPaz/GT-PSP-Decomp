/* GT PSP EBOOT 0x0003f08c - leaf helper */
#include "gen_front_02.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_mreplayinfo_0003f08c(u32 *object, void *object2)
{
  GenFrame_0003f08c frame;
  void *handle;
  s32 offset;
  s32 state;
  gen_callee_0003d8b4(&frame.f_24, object2);
  if (frame.f_24 == 0)
  {
    gen_callee_00257b7c(gen_str_00498584);
  }
  handle = gen_callee4_0003d77c(frame.f_24);
  gen_callee2_002579ec(&frame.f_24);
  offset = gen_callee_0008ab9c(handle);
  gen_callee2_00381eb8(&frame.f_2c, offset + 0x20, frame.f_2f);
  gen_callee_002692d4(&frame.f_28, &frame.f_2c);
  if (object != (&frame.f_28))
  {
    gen_callee4_00257ad8(object, frame.f_28);
  }
  gen_callee_002579ec(&frame.f_28);
  if (((GT_LOAD_P(u8, frame.f_2c) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_0035c804(GT_LOAD_P(u8, frame.f_2c) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_0038142c(GT_LOAD_P(u8, frame.f_2c) + (-0xc), &frame.f_30);
  }
  return;
}
