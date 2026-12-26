/* GT PSP EBOOT 0x0039ee08 - leaf helper */
#include "r7u_light.h"

void fn_str_linear_attenuation_0039ee08(void)
{
  s32 tmp;
  if ((r7u_data_00571418 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00571418), tmp != 0)))
  {
    r7u_callee_0039edc4(&r7u_ptr_00571d08, r7u_str_0049c264, 0x6c);
    GT_STORE_P(r7u_ptr_00571d08 , &r7u_ptr_004bcae0);
    r7u_callee_0039988c();
    r7u_callee_00360494(&r7u_data_00571418);
    return;
  }
  return;
}
