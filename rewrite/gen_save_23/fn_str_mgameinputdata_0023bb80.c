/* GT PSP EBOOT 0x0023bb80 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_mgameinputdata_0023bb80(s32 *object, void *object2)
{
  GenFrame_0023bb80 frame;
  s32 offset;
  void *handle;
  gen_callee_2e5f59_0023b684(&frame.f_30, object2);
  gen_callee_26dd4b_0023b8e8(frame.f_2c);
  if (frame.f_30 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a9a84);
  }
  offset = frame.f_2c[0];
  if (frame.f_2c[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a9a70);
  }
  handle = gen_callee_44c113_0031dc64(frame.f_30 + 0x18);
  gen_callee_2f4e42_0031d858(offset + 0x14, handle);
  if (object != frame.f_2c)
  {
    gen_callee_443aaf_00257ad8(object, frame.f_2c[0]);
  }
  gen_callee_5725f3_002579ec(frame.f_2c);
  return gen_callee_5725f3_002579ec(&frame.f_30);
}
