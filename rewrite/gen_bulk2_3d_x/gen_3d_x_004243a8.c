/* GT PSP EBOOT 0x004243a8 - leaf helper */
#include "gen_bulk2_3d_x.h"

u32 gen_3d_x_004243a8(GenObj_3d_x_arg0_bd4cc2 *value)
{
  GenFrame_004243a8 frame;
  s32 state;
  gen_callee_00272aa0(frame.f_20);
  state = value->f_8;
  if (state == 0)
  {
    gen_callee_00257b7c(gen_str_004ad4e0);
  }
  gen_callee_002600ec(state, frame.f_20);
  if ((((void *) value) + 4) != frame.f_20)
  {
    gen_callee_00257ad8(((void *) value) + 4, frame.f_20[0]);
  }
  return gen_callee_002579ec(frame.f_20);
}
