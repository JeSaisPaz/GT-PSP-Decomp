/* GT PSP EBOOT 0x003c7afc - leaf helper */
#include "r7u_scene.h"

void fn_str_shadowintensityoffset_003c7afc(void)
{
  s32 tmp;
  if ((r7u_data_00572240 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00572240), tmp != 0)))
  {
    r7u_callee_003c7ab8(&r7u_ptr_00572894, r7u_str_0049d054, 0xc);
    GT_STORE_P(r7u_ptr_00572894 , &r7u_ptr_004c0698);
    r7u_callee_003c1f4c();
    r7u_callee_00360494(&r7u_data_00572240);
    return;
  }
  return;
}
