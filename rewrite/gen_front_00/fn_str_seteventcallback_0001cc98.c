/* GT PSP EBOOT 0x0001cc98 - leaf helper */
#include "gen_front_00.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_seteventcallback_0001cc98(s32 *object)
{
  s32 state;
  s32 state2;
  state = *object;
  if (state == 0)
  {
    gen_callee_00257b7c(gen_str_0049538c);
  }
  gen_calleefix1_00382fb0(state, gen_str_00495394, gen_func_0001cc0c);
  state2 = *object;
  if (state2 == 0)
  {
    gen_callee_00257b7c(gen_str_0049538c);
  }
  return gen_calleefix1_00382fb0(state2, gen_str_004953a8, gen_func_0001cbd4);
}
