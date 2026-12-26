/* GT PSP EBOOT 0x0023bc30 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_mgameport_0023bc30(u8 *object, void *object2)
{
  GenFrame_0023bc30 frame;
  gen_callee_cc64b2_0023b76c(frame.f_1c, object2);
  if (frame.f_1c[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a9a50);
  }
  gen_callee_666825_002692d4(&frame.f_20, frame.f_1c[0] + 0x108);
  if (((void *) object) != (&frame.f_20))
  {
    gen_callee_a4acde_00257ad8(object, frame.f_20);
  }
  gen_callee_3403e7_002579ec(&frame.f_20);
  return gen_callee_5725f3_002579ec(frame.f_1c);
}
