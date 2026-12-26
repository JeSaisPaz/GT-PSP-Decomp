/* GT PSP EBOOT 0x0039e360 - leaf helper */
#include "r7u_light.h"

void fn_str_basenear_0039e360(void)
{
  s32 tmp;
  if ((r7u_data_00571538 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00571538), tmp != 0)))
  {
    r7u_callee_0039c034(&r7u_ptr_00571ce8, r7u_str_0049c240, 0);
    GT_STORE_P(r7u_ptr_00571ce8 , &r7u_ptr_004bc268);
    r7u_callee_00399ce4();
    r7u_callee_00360494(&r7u_data_00571538);
    return;
  }
  return;
}
