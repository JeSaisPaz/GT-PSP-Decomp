/* GT PSP EBOOT 0x0023c6e4 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_mgameinputdata_0023c6e4(u8 *object, void *object2)
{
  GenFrame_0023c6e4 frame;
  gen_callee_2e5f59_0023b684(&frame.f_9c, object2);
  if (frame.f_9c == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a9a84);
  }
  gen_callee_3f79ff_0023c64c(&frame.f_a0, frame.f_9c, frame.f_98, 0x80);
  if (((void *) object) != (&frame.f_a0))
  {
    gen_callee_a4acde_00257ad8(object, frame.f_a0);
  }
  gen_callee_3403e7_002579ec(&frame.f_a0);
  return gen_callee_5725f3_002579ec(&frame.f_9c);
}
