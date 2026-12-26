/* GT PSP EBOOT 0x00260d88 - leaf helper */
#include "r4u_thread.h"

u8 *r4u_thread_00260d88(void)
{
  s32 state;
  if ((r4u_u8_004fb270 == '\0') && ((state = r4u_callee_0036041c(r4u_arrs8_004fb270), state != 0)))
  {
    r4u_callee_00260d64(r4u_arru32_004fb288);
    r4u_callee_00360494(r4u_arru8_004fb270);
    r4u_callee_00373b1c(r4u_code_00260e14);
  }
  return r4u_arru8_004fb288;
}
