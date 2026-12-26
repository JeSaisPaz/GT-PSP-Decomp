/* GT PSP EBOOT 0x0039e1e4 - leaf helper */
#include "r7u_light.h"

void r7u_light_0039e1e4(void)
{
  s32 tmp;
  if ((r7u_data_00571528 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00571528), tmp != 0)))
  {
    r7u_callee_0039e1a0(&r7u_ptr_00571cc8, &r7u_data_0049c1c0, 8);
    GT_STORE_P(r7u_ptr_00571cc8 , &r7u_ptr_004bc3c0);
    r7u_callee_00399ce4();
    r7u_callee_00360494(&r7u_data_00571528);
    return;
  }
  return;
}
