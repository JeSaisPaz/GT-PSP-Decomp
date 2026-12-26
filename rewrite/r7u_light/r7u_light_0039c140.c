/* GT PSP EBOOT 0x0039c140 - leaf helper */
#include "r7u_light.h"

void r7u_light_0039c140(void)
{
  s32 tmp;
  if ((r7u_data_00571438 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00571438), tmp != 0)))
  {
    r7u_callee_0039c0fc(&r7u_ptr_00571be4, r7u_str_0049c1a8, 0);
    GT_STORE_P(r7u_ptr_00571be4 , &r7u_ptr_004bc0e8);
    r7u_callee_0039a5dc();
    r7u_callee_00360494(&r7u_data_00571438);
    return;
  }
  return;
}
