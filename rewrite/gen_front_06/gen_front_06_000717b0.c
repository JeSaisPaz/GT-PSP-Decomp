/* GT PSP EBOOT 0x000717b0 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_06_000717b0(void *value, void *value2)
{
  s32 state;
  state = gen_callee_d54b6a_000716f0(value, gen_tbl_0049bf90, value2);
  if (state == 0)
  {
    return state;
  }
  return gen_callee_35e578_000669a0(state, 2);
}
