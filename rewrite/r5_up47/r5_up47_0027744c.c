/* GT PSP EBOOT 0x0027744c - leaf helper */
#include "r5_up47.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 r5_up47_0027744c(GenObj_up47_arg0_5c4f79 *value, u32 value2)
{
  s32 state;
  gen_callee_d4499e_002594a0(value, value2);
  state = value->f_14;
  if (state == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004ad2b8);
  }
  return gen_callee_d8d755_00277e18(state, value2);
}
