/* GT PSP EBOOT 0x00075fc8 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_00075fc8(u32 *object, u32 value2)
{
  void *handle;
  s32 state;
  handle = gen_callee_6a5a9e_000672f4(*object);
  if ((handle != 0) && ((state = gen_callee_c16517_00066950(handle, gen_tbl_0049c08c), state != 0)))
  {
    gen_callee_413974_00066b7c(handle);
  }
  gen_callee_f212b4_00075e14(object, value2);
  return;
}
