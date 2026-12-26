/* GT PSP EBOOT 0x0039f5d8 - leaf helper */
#include "r7u_light.h"

void r7u_light_0039f5d8(void)
{
  s32 tmp;
  if ((r7u_data_00571480 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00571480), tmp != 0)))
  {
    r7u_callee_0039f594(&r7u_ptr_00571d98, r7u_str_0049c2d0, 0x10);
    r7u_data_00571da8 = 4;
    GT_STORE_P(r7u_ptr_00571d98 , &r7u_ptr_004bc860);
    r7u_callee_0039988c();
    r7u_callee_00360494(&r7u_data_00571480);
    return;
  }
  return;
}
