/* GT PSP EBOOT 0x003c839c - leaf helper */
#include "r7u_scene.h"

void fn_str_smoke_dirt_003c839c(void)
{
  s32 tmp;
  if ((r7u_data_005722f8 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_005722f8), tmp != 0)))
  {
    r7u_callee_003c8358(&r7u_ptr_00572904, r7u_str_0049d158, 0x478);
    GT_STORE_P(r7u_ptr_00572904 , &r7u_ptr_004c0bb8);
    r7u_callee_003c2550();
    r7u_callee_00360494(&r7u_data_005722f8);
    return;
  }
  return;
}
