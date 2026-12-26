/* GT PSP EBOOT 0x003c866c - leaf helper */
#include "r7u_scene.h"

void fn_str_smoke_green_003c866c(void)
{
  s32 tmp;
  if ((r7u_data_00572310 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00572310), tmp != 0)))
  {
    r7u_callee_003c8628(&r7u_ptr_00572934, r7u_str_0049d180, 0x448);
    GT_STORE_P(r7u_ptr_00572934 , &r7u_ptr_004c0ac8);
    r7u_callee_003c2550();
    r7u_callee_00360494(&r7u_data_00572310);
    return;
  }
  return;
}
