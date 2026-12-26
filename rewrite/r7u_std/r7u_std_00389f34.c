/* GT PSP EBOOT 0x00389f34 - leaf helper */
#include "r7u_std.h"

GT_PTR32(void) *r7u_std_00389f34(void)
{
  s32 tmp;
  if ((r7u_data_005711d0 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_005711d0), tmp != 0)))
  {
    GT_STORE_P(r7u_ptr_005711d8 , &r7u_ptr_004badc8);
    r7u_callee_00360494(&r7u_data_005711d0);
  }
  return &r7u_ptr_005711d8;
}
