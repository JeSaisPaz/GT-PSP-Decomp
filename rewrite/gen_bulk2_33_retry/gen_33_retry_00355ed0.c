/* GT PSP EBOOT 0x00355ed0 - leaf helper */
#include "gen_bulk2_33_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_33_retry_00355ed0(GenObj_33_retry_arg0_387047 *value)
{
  s8 state;
  state = ((u8) value->f_204);
  if (state != (-1))
  {
    do
    {
      gen_callee_e9a099_00355bc0(value, &value->f_204, state);
      gen_callee_a85cfd_00355d6c(value, state);
      state = ((u8) value->f_204);
    }
    while (state != (-1));
  }
  return;
}
