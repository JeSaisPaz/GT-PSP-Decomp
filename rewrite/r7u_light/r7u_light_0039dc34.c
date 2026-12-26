/* GT PSP EBOOT 0x0039dc34 - leaf helper */
#include "r7u_light.h"

void r7u_light_0039dc34(void)
{
  s32 tmp;
  if ((r7u_data_005714a0 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_005714a0), tmp != 0)))
  {
    r7u_callee_0039c098(&r7u_ptr_00571c78, r7u_str_0049c1ec, 0);
    GT_STORE_P(r7u_ptr_00571c78 , &r7u_ptr_004bc1a8);
    r7u_callee_0039a328();
    r7u_callee_00360494(&r7u_data_005714a0);
    return;
  }
  return;
}
