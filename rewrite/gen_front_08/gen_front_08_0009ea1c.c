/* GT PSP EBOOT 0x0009ea1c - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_0009ea1c(GenObj_front_08_arg0_d13a57 *value, s32 value2, void *value3)
{
  s32 state;
  state = (s32) (*((s8 *) (((void *) GT_LOAD_P(void, value->f_c)) + value2)));
  if (state != (-1))
  {
    value2 = state;
  }
  return gen_callee_a11ed4_0009e934(value->f_4 + (value2 * 0x7c), value3);
}
