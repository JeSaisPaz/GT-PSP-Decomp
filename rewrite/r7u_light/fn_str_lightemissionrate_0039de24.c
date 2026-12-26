/* GT PSP EBOOT 0x0039de24 - leaf helper */
#include "r7u_light.h"

void fn_str_lightemissionrate_0039de24(void)
{
  s32 tmp;
  if ((r7u_data_00571508 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00571508), tmp != 0)))
  {
    r7u_callee_0039dde0(&r7u_ptr_00571c88, r7u_str_0049c1f4, 0x18);
    GT_STORE_P(r7u_ptr_00571c88 , &r7u_ptr_004bc500);
    r7u_callee_00399ce4();
    r7u_callee_00360494(&r7u_data_00571508);
    return;
  }
  return;
}
