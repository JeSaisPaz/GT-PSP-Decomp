/* GT PSP EBOOT 0x0039ed18 - leaf helper */
#include "r7u_light.h"

void fn_str_quadratic_attenuation_0039ed18(void)
{
  s32 tmp;
  if ((r7u_data_00571410 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00571410), tmp != 0)))
  {
    r7u_callee_0039ecd4(&r7u_ptr_00571cf8, r7u_str_0049c24c, 0x70);
    GT_STORE_P(r7u_ptr_00571cf8 , &r7u_ptr_004bcb30);
    r7u_callee_0039988c();
    r7u_callee_00360494(&r7u_data_00571410);
    return;
  }
  return;
}
