/* GT PSP EBOOT 0x0039dab8 - leaf helper */
#include "r7u_light.h"

void r7u_light_0039dab8(void)
{
  s32 tmp;
  if ((r7u_data_00571490 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00571490), tmp != 0)))
  {
    r7u_callee_0039da74(&r7u_ptr_00571c58, &r7u_data_0049c1e4, 0x20);
    GT_STORE_P(r7u_ptr_00571c58 , &r7u_ptr_004bc750);
    r7u_callee_0039a328();
    r7u_callee_00360494(&r7u_data_00571490);
    return;
  }
  return;
}
