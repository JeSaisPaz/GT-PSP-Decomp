/* GT PSP EBOOT 0x0039d964 - leaf helper */
#include "r7u_light.h"

void fn_str_worldcarlight_0039d964(void)
{
  s32 tmp;
  if ((r7u_data_00571450 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00571450), tmp != 0)))
  {
    r7u_callee_0039d920(&r7u_ptr_00571c48, r7u_str_0049c1d4, 0x3dc);
    GT_STORE_P(r7u_ptr_00571c48 , &r7u_ptr_004bcc90);
    r7u_callee_0039a328();
    r7u_callee_00360494(&r7u_data_00571450);
    return;
  }
  return;
}
