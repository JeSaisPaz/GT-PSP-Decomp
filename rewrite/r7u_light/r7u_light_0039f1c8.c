/* GT PSP EBOOT 0x0039f1c8 - leaf helper */
#include "r7u_light.h"

void r7u_light_0039f1c8(void)
{
  s32 tmp;
  if ((r7u_data_00571460 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00571460), tmp != 0)))
  {
    r7u_callee_0039f184(&r7u_ptr_00571d48, &r7u_data_0049c2ac, 0x50);
    r7u_data_00571d58 = 4;
    GT_STORE_P(r7u_ptr_00571d48 , &r7u_ptr_004bc9a0);
    r7u_callee_0039988c();
    r7u_callee_00360494(&r7u_data_00571460);
    return;
  }
  return;
}
