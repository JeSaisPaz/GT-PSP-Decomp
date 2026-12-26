/* GT PSP EBOOT 0x00264c3c - leaf helper */
#include "r5_up20.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"

u8 *r5_up20_00264c3c(void)
{
  s32 state;
  if ((gen_u8_004fb210 == '\0') && ((state = gen_callee_0e5a05_0036041c(gen_arrs8_004fb210), state != 0)))
  {
    gen_callee_f7702d_00264c18(gen_arru32_004fb2e8);
    gen_callee_a3228d_00360494(gen_arru8_004fb210);
    gen_callee_f4ab13_00373b1c(gen_code_00264cc8);
  }
  return gen_arru8_004fb2e8;
}
