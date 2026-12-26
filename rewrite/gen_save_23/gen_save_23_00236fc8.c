/* GT PSP EBOOT 0x00236fc8 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_save_23_00236fc8(u32 *object, void *object2)
{
  GenFrame_00236fc8 frame;
  float fvalue;
  gen_callee_f12bff_002369d0(&frame.f_20, object2);
  if (frame.f_20 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a9544);
  }
  fvalue = gen_callee_70f18f_00236320(frame.f_20);
  gen_callee_b1b8e1_00283eec(frame.f_1c, fvalue);
  if (object != frame.f_1c)
  {
    gen_callee_421647_00257ad8(object, frame.f_1c[0]);
  }
  gen_callee_3403e7_002579ec(frame.f_1c);
  return gen_callee_5725f3_002579ec(&frame.f_20);
}
