/* GT PSP EBOOT 0x0006e3f4 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_0006e3f4(GenObj_front_06_arg0_4eda98 *value, u32 value2)
{
  s32 state;
  void *handle;
  handle = ((void *) value) + 0x130;
  gen_callee_31424c_0034a648(handle);
  if (((value->f_100 << 0x1e) < 0) && ((state = gen_callee_f8e2ec_00068be8(value2, handle, value->f_104), state != 0)))
  {
    gen_callee_ef32d0_0034c7b8(handle);
    return;
  }
  return;
}
