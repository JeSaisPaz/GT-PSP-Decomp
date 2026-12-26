/* GT PSP EBOOT 0x0039f0d8 - leaf helper */
#include "r7u_light.h"

void fn_str_spot_exponent_0039f0d8(void)
{
  s32 tmp;
  if ((r7u_data_00571430 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00571430), tmp != 0)))
  {
    r7u_callee_0039f094(&r7u_ptr_00571d38, r7u_str_0049c29c, 0x60);
    GT_STORE_P(r7u_ptr_00571d38 , &r7u_ptr_004bc9f0);
    r7u_callee_0039988c();
    r7u_callee_00360494(&r7u_data_00571430);
    return;
  }
  return;
}
