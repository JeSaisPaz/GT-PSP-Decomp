/* GT PSP EBOOT 0x003893f8 - leaf helper */
#include "r7u_std.h"

GT_PTR32(void) *r7u_std_003893f8(void)
{
  s32 tmp;
  if ((r7u_data_00571170 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00571170), tmp != 0)))
  {
    GT_STORE_P(r7u_ptr_00571178 , &r7u_ptr_004baba8);
    r7u_callee_00360494(&r7u_data_00571170);
  }
  return &r7u_ptr_00571178;
}
