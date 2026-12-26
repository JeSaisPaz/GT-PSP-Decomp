/* GT PSP EBOOT 0x00001cf4 - leaf helper */
#include "gen_front_00.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u8 *gen_front_00001cf4(void)
{
  s32 state;
  if ((gen_u8_004de8d0 == '\0') && ((state = gen_callee_0036041c(gen_arrs8_004de8d0), state != 0)))
  {
    gen_callee_0029f034(gen_arru32_004de8d8);
    gen_callee_00360494(gen_arru8_004de8d0);
    gen_callee_00373b1c(gen_arru8_00001cec);
  }
  return gen_arru8_004de8d8;
}
