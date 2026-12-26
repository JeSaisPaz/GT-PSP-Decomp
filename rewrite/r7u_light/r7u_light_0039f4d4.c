/* GT PSP EBOOT 0x0039f4d4 - leaf helper */
#include "r7u_light.h"

void r7u_light_0039f4d4(void)
{
  s32 tmp;
  if ((r7u_data_00571478 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00571478), tmp != 0)))
  {
    r7u_callee_0039f490(&r7u_ptr_00571d84, r7u_str_0049c2c8, 0x20);
    r7u_data_00571d94 = 4;
    GT_STORE_P(r7u_ptr_00571d84 , &r7u_ptr_004bc8b0);
    r7u_callee_0039988c();
    r7u_callee_00360494(&r7u_data_00571478);
    return;
  }
  return;
}
