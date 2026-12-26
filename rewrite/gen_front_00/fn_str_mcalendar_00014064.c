/* GT PSP EBOOT 0x00014064 - leaf helper */
#include "gen_front_00.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_mcalendar_00014064(u32 value1, void *object2)
{
  (void) value1;
  GenFrame_00014064 frame;
  void *handle;
  gen_callee_00013fcc(frame.f_20, object2);
  if (frame.f_20[0] == 0)
  {
    gen_callee_00257b7c(gen_str_00494d6c);
  }
  handle = gen_callee2_00013a54(frame.f_20[0]);
  gen_callee_002579ec(frame.f_20);
  return gen_callee2_00013960(handle);
}
