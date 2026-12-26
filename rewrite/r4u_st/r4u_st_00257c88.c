/* GT PSP EBOOT 0x00257c88 - leaf helper */
#include "r4u_st.h"

u8 *r4u_st_00257c88(void)
{
  s32 state;
  if ((r4u_u8_004fb138 == '\0') && ((state = r4u_callee_0036041c(r4u_arrs8_004fb138), state != 0)))
  {
    r4u_callee_003304b0(r4u_arru8_004fb140);
    r4u_callee_00360494(r4u_arru8_004fb138);
    r4u_callee_00373b1c(r4u_code_00257c7c);
  }
  return r4u_arru8_004fb140;
}
