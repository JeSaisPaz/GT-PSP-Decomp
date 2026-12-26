/* GT PSP EBOOT 0x00004bc8 - leaf helper */
#include "gen_front_00.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_hmaparray_00004bc8(u32 *object, void *object2)
{
  GenFrame_00004bc8 frame;
  gen_callee_000048c8(&frame.f_20, object2);
  if (frame.f_20 == 0)
  {
    gen_callee_00257b7c(gen_str_0049409c);
  }
  gen_callee_0027cfa4(frame.f_1c, frame.f_20 + 0x14);
  if (object != frame.f_1c)
  {
    gen_callee3_00257ad8(object, frame.f_1c[0]);
  }
  gen_callee2_002579ec(frame.f_1c);
  return gen_callee_002579ec(&frame.f_20);
}
