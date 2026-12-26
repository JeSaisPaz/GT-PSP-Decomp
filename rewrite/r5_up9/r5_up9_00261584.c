/* GT PSP EBOOT 0x00261584 - leaf helper */
#include "r5_up9.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u8 *r5_up9_00261584(void)
{
  s32 state;
  if ((gen_u8_004fb268 == '\0') && ((state = gen_callee_0e5a05_0036041c(gen_arrs8_004fb268), state != 0)))
  {
    gen_callee_95e358_00261560(gen_arru32_004fb290);
    gen_callee_a3228d_00360494(gen_arru8_004fb268);
    gen_callee_f4ab13_00373b1c(gen_code_00261610);
  }
  return gen_arru8_004fb290;
}
