/* GT PSP EBOOT 0x0039e004 - leaf helper */
#include "r7u_light.h"

void fn_str_brakeglowrate_0039e004(void)
{
  s32 tmp;
  if ((r7u_data_00571518 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00571518), tmp != 0)))
  {
    r7u_callee_0039dfc0(&r7u_ptr_00571ca8, r7u_str_0049c214, 0x10);
    GT_STORE_P(r7u_ptr_00571ca8 , &r7u_ptr_004bc460);
    r7u_callee_00399ce4();
    r7u_callee_00360494(&r7u_data_00571518);
    return;
  }
  return;
}
