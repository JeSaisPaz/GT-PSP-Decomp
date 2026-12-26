/* GT PSP EBOOT 0x003c7d68 - leaf helper */
#include "r7u_scene.h"

void fn_str_shadowscale_003c7d68(void)
{
  s32 tmp;
  if ((r7u_data_00572258 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00572258), tmp != 0)))
  {
    r7u_callee_003c1f08(&r7u_ptr_005728c4, r7u_str_0049d094, 0);
    GT_STORE_P(r7u_ptr_005728c4 , &r7u_ptr_004c0538);
    r7u_callee_003c1f4c();
    r7u_callee_00360494(&r7u_data_00572258);
    return;
  }
  return;
}
