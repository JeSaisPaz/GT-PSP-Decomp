/* GT PSP EBOOT 0x003c893c - leaf helper */
#include "r7u_scene.h"

void fn_str_roadintensity_003c893c(void)
{
  s32 tmp;
  if ((r7u_data_00572328 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00572328), tmp != 0)))
  {
    r7u_callee_003c88f8(&r7u_ptr_00572964, r7u_str_0049d19c, 0x3fc);
    GT_STORE_P(r7u_ptr_00572964 , &r7u_ptr_004c08c8);
    r7u_callee_003c2550();
    r7u_callee_00360494(&r7u_data_00572328);
    return;
  }
  return;
}
