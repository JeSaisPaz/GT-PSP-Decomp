/* GT PSP EBOOT 0x0039d678 - leaf helper */
#include "r7u_light.h"

void r7u_light_0039d678(void)
{
  s32 tmp;
  if ((r7u_data_005714f8 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_005714f8), tmp != 0)))
  {
    r7u_callee_0039d634(&r7u_ptr_00571c24, &r7u_data_0049c1c4, 0x10);
    GT_STORE_P(r7u_ptr_00571c24 , &r7u_ptr_004bc660);
    r7u_callee_00399ab8();
    r7u_callee_00360494(&r7u_data_005714f8);
    return;
  }
  return;
}
