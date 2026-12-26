/* GT PSP EBOOT 0x0023df4c - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_mdomnode_0023df4c(u32 *object, void *object2)
{
  GenFrame_0023df4c frame;
  s32 state;
  gen_callee_2e6928_0023ce90(&frame.f_2c, object2);
  if (frame.f_2c == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a9bfc);
  }
  gen_callee_5dc774_00384f44(&frame.f_28, frame.f_2c + 0x44);
  gen_callee_90caa8_002692d4(&frame.f_24, &frame.f_28);
  if (object != (&frame.f_24))
  {
    gen_callee_a4acde_00257ad8(object, frame.f_24);
  }
  gen_callee_3403e7_002579ec(&frame.f_24);
  if (((GT_LOAD_P(u8, frame.f_28) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_28) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_28) + (-0xc), frame.f_30);
  }
  return gen_callee_5725f3_002579ec(&frame.f_2c);
}
