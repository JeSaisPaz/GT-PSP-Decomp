/* GT PSP EBOOT 0x00080758 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_00080758(GenObj_front_08_arg0_bfe499 *value)
{
  s32 state;
  state = gen_callee_a42869_000672c4(value->f_8);
  if ((-1) < state)
  {
    value->f_12 = (s16) state;
  }
  return state;
}
