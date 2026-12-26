/* GT PSP EBOOT 0x000499f0 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_mcardriverparameter_000499f0(u32 value1, void *object2)
{
  (void) object2;
  (void) value1;
  GenFrame_000499f0 frame;
  void *handle;
  gen_callee_233c0a_00049660(frame.f_20, object2);
  if (frame.f_20[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_00499198);
  }
  handle = gen_callee_082a60_000493d8(frame.f_20[0]);
  gen_callee_5725f3_002579ec(frame.f_20);
  return gen_callee_1be963_0009393c(handle);
}
