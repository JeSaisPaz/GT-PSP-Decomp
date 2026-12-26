/* GT PSP EBOOT 0x0039e0f4 - leaf helper */
#include "r7u_light.h"

void fn_str_envmaprate_0039e0f4(void)
{
  s32 tmp;
  if ((r7u_data_00571520 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00571520), tmp != 0)))
  {
    r7u_callee_0039e0b0(&r7u_ptr_00571cb8, r7u_str_0049c224, 0xc);
    GT_STORE_P(r7u_ptr_00571cb8 , &r7u_ptr_004bc410);
    r7u_callee_00399ce4();
    r7u_callee_00360494(&r7u_data_00571520);
    return;
  }
  return;
}
