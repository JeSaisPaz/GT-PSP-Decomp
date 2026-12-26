/* GT PSP EBOOT 0x0039d498 - leaf helper */
#include "r7u_light.h"

void r7u_light_0039d498(void)
{
  s32 tmp;
  if ((r7u_data_005714e8 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_005714e8), tmp != 0)))
  {
    r7u_callee_0039d454(&r7u_ptr_00571c04, &r7u_data_0049c1b8, 0x18);
    GT_STORE_P(r7u_ptr_00571c04 , &r7u_ptr_004bc700);
    r7u_callee_00399ab8();
    r7u_callee_00360494(&r7u_data_005714e8);
    return;
  }
  return;
}
