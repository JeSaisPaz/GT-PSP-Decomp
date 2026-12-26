/* GT PSP EBOOT 0x0039c210 - leaf helper */
#include "r7u_light.h"

void r7u_light_0039c210(void)
{
  s32 tmp;
  if ((r7u_data_00571408 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00571408), tmp != 0)))
  {
    r7u_callee_0039c1cc(&r7u_ptr_00571bf4, &r7u_data_0049c1b0, 0);
    GT_STORE_P(r7u_ptr_00571bf4 , &r7u_ptr_004bbfb8);
    r7u_callee_0039a808();
    r7u_callee_00360494(&r7u_data_00571408);
    return;
  }
  return;
}
