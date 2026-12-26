/* GT PSP EBOOT 0x003c7cdc - leaf helper */
#include "r7u_scene.h"

void fn_str_shadowintensityscale_003c7cdc(void)
{
  s32 tmp;
  if ((r7u_data_00572250 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00572250), tmp != 0)))
  {
    r7u_callee_003c7c98(&r7u_ptr_005728b4, r7u_str_0049d07c, 4);
    GT_STORE_P(r7u_ptr_005728b4 , &r7u_ptr_004c05f8);
    r7u_callee_003c1f4c();
    r7u_callee_00360494(&r7u_data_00572250);
    return;
  }
  return;
}
