/* GT PSP EBOOT 0x003c224c - leaf helper */
#include "r7u_scene.h"

void fn_str_afterfirecolor_003c224c(void)
{
  s32 tmp;
  if ((r7u_data_00572278 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00572278), tmp != 0)))
  {
    r7u_callee_003c2178(&r7u_ptr_0057281c, r7u_str_0049ce8c, 0);
    r7u_data_0057282c = 4;
    GT_STORE_P(r7u_ptr_0057281c , &r7u_ptr_004c0400);
    r7u_callee_003c21bc();
    r7u_callee_00360494(&r7u_data_00572278);
    return;
  }
  return;
}
