/* GT PSP EBOOT 0x0023bad8 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_mgameinputdata_0023bad8(s32 *object, void *object2)
{
  GenFrame_0023bad8 frame;
  s32 offset;
  gen_callee_2e5f59_0023b684(&frame.f_30, object2);
  gen_callee_dd3b2d_0023b848(frame.f_2c);
  if (frame.f_30 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a9a84);
  }
  offset = frame.f_2c[0];
  if (frame.f_2c[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a9a5c);
  }
  gen_callee_e7a629_0031d71c(offset + 0x14, frame.f_30 + 0x1c);
  if (object != frame.f_2c)
  {
    gen_callee_443aaf_00257ad8(object, frame.f_2c[0]);
  }
  gen_callee_5725f3_002579ec(frame.f_2c);
  return gen_callee_5725f3_002579ec(&frame.f_30);
}
