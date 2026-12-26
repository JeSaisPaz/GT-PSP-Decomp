/* GT PSP EBOOT 0x003c848c - leaf helper */
#include "r7u_scene.h"

void fn_str_smoke_gravel_003c848c(void)
{
  s32 tmp;
  if ((r7u_data_00572300 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00572300), tmp != 0)))
  {
    r7u_callee_003c8448(&r7u_ptr_00572914, r7u_str_0049d164, 0x468);
    GT_STORE_P(r7u_ptr_00572914 , &r7u_ptr_004c0b68);
    r7u_callee_003c2550();
    r7u_callee_00360494(&r7u_data_00572300);
    return;
  }
  return;
}
