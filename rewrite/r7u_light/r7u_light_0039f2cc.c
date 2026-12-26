/* GT PSP EBOOT 0x0039f2cc - leaf helper */
#include "r7u_light.h"

void r7u_light_0039f2cc(void)
{
  s32 tmp;
  if ((r7u_data_00571468 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00571468), tmp != 0)))
  {
    r7u_callee_0039f288(&r7u_ptr_00571d5c, r7u_str_0049c2b4, 0x40);
    r7u_data_00571d6c = 4;
    GT_STORE_P(r7u_ptr_00571d5c , &r7u_ptr_004bc950);
    r7u_callee_0039988c();
    r7u_callee_00360494(&r7u_data_00571468);
    return;
  }
  return;
}
