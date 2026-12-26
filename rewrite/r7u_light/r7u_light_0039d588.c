/* GT PSP EBOOT 0x0039d588 - leaf helper */
#include "r7u_light.h"

void r7u_light_0039d588(void)
{
  s32 tmp;
  if ((r7u_data_005714f0 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_005714f0), tmp != 0)))
  {
    r7u_callee_0039d544(&r7u_ptr_00571c14, &r7u_data_0049c1c0, 0x14);
    GT_STORE_P(r7u_ptr_00571c14 , &r7u_ptr_004bc6b0);
    r7u_callee_00399ab8();
    r7u_callee_00360494(&r7u_data_005714f0);
    return;
  }
  return;
}
