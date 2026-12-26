/* GT PSP EBOOT 0x00228248 - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u8 *gen_save_22_00228248(void)
{
  s32 state;
  if ((gen_u8_004f25a8 == '\0') && ((state = gen_callee_0e5a05_0036041c(gen_arrs8_004f25a8), state != 0)))
  {
    gen_callee_0dfb2a_0029f034(gen_arru32_004f25b0);
    gen_callee_a3228d_00360494(gen_arru8_004f25a8);
    gen_callee_f4ab13_00373b1c(gen_code_00228240);
  }
  return gen_arru8_004f25b0;
}
