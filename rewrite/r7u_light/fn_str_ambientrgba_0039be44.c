/* GT PSP EBOOT 0x0039be44 - leaf helper */
#include "r7u_light.h"

void fn_str_ambientrgba_0039be44(void)
{
  s32 tmp;
  if ((r7u_data_00571458 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00571458), tmp != 0)))
  {
    r7u_callee_0039be00(&r7u_ptr_00571bd0, r7u_str_0049c19c, 0);
    r7u_data_00571be0 = 4;
    GT_STORE_P(r7u_ptr_00571bd0 , &r7u_ptr_004bcbd0);
    r7u_callee_00399648();
    r7u_callee_00360494(&r7u_data_00571458);
    return;
  }
  return;
}
