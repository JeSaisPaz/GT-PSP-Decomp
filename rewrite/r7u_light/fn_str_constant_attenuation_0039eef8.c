/* GT PSP EBOOT 0x0039eef8 - leaf helper */
#include "r7u_light.h"

void fn_str_constant_attenuation_0039eef8(void)
{
  s32 tmp;
  if ((r7u_data_00571420 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00571420), tmp != 0)))
  {
    r7u_callee_0039eeb4(&r7u_ptr_00571d18, r7u_str_0049c278, 0x68);
    GT_STORE_P(r7u_ptr_00571d18 , &r7u_ptr_004bca90);
    r7u_callee_0039988c();
    r7u_callee_00360494(&r7u_data_00571420);
    return;
  }
  return;
}
