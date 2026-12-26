/* GT PSP EBOOT 0x000717ec - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_000717ec(void *value, void *value2)
{
  void *handle;
  s32 state;
  s32 state2;
  handle = gen_callee_960850_000716f0(value, 0, value2);
  if (((handle == 0) || ((state = gen_callee_c16517_00066950(handle, gen_tbl_0049bf94), state != 0))) || ((state2 = gen_callee_c16517_00066950(handle, gen_tbl_0049bf90), state2 != 0)))
  {
    return;
  }
  gen_callee_413974_00066b7c(handle);
  return;
}
