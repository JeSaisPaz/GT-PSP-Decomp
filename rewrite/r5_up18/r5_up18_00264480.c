/* GT PSP EBOOT 0x00264480 - leaf helper */
#include "r5_up18.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"

u8 *r5_up18_00264480(void)
{
  s32 state;
  if ((gen_u8_004fb228 == '\0') && ((state = gen_callee_0e5a05_0036041c(gen_arrs8_004fb228), state != 0)))
  {
    gen_callee_bb4e73_0026445c(gen_arru32_004fb2d0);
    gen_callee_a3228d_00360494(gen_arru8_004fb228);
    gen_callee_f4ab13_00373b1c(gen_code_0026450c);
  }
  return gen_arru8_004fb2d0;
}
