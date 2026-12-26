/* GT PSP EBOOT 0x0039f678 - leaf helper */
#include "r7u_light.h"

void fn_str_position_0039f678(void)
{
  s32 tmp;
  if ((r7u_data_00571488 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00571488), tmp != 0)))
  {
    r7u_callee_0039bf6c(&r7u_ptr_00571dac, r7u_str_0049c2d8, 0);
    r7u_data_00571dbc = 4;
    GT_STORE_P(r7u_ptr_00571dac , &r7u_ptr_004bc7a0);
    r7u_callee_0039988c();
    r7u_callee_00360494(&r7u_data_00571488);
    return;
  }
  return;
}
