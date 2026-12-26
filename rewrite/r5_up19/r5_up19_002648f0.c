/* GT PSP EBOOT 0x002648f0 - leaf helper */
#include "r5_up19.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"

u8 *r5_up19_002648f0(void)
{
  s32 state;
  if ((gen_u8_004fb218 == '\0') && ((state = gen_callee_0e5a05_0036041c(gen_arrs8_004fb218), state != 0)))
  {
    gen_callee_2c8039_002648cc(gen_arru32_004fb2e0);
    gen_callee_a3228d_00360494(gen_arru8_004fb218);
    gen_callee_f4ab13_00373b1c(gen_code_0026497c);
  }
  return gen_arru8_004fb2e0;
}
