/* GT PSP EBOOT 0x003c791c - leaf helper */
#include "r7u_scene.h"

void fn_str_shadowspecularintensityoffse_003c791c(void)
{
  s32 tmp;
  if ((r7u_data_00572230 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00572230), tmp != 0)))
  {
    r7u_callee_003c78d8(&r7u_ptr_00572874, r7u_str_0049d01c, 0x14);
    GT_STORE_P(r7u_ptr_00572874 , &r7u_ptr_004c0738);
    r7u_callee_003c1f4c();
    r7u_callee_00360494(&r7u_data_00572230);
    return;
  }
  return;
}
