/* GT PSP EBOOT 0x0039f3d0 - leaf helper */
#include "r7u_light.h"

void fn_str_specular_0039f3d0(void)
{
  s32 tmp;
  if ((r7u_data_00571470 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00571470), tmp != 0)))
  {
    r7u_callee_0039f38c(&r7u_ptr_00571d70, r7u_str_0049c2bc, 0x30);
    r7u_data_00571d80 = 4;
    GT_STORE_P(r7u_ptr_00571d70 , &r7u_ptr_004bc900);
    r7u_callee_0039988c();
    r7u_callee_00360494(&r7u_data_00571470);
    return;
  }
  return;
}
