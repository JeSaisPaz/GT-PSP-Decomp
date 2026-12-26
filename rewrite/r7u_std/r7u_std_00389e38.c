/* GT PSP EBOOT 0x00389e38 - leaf helper */
#include "r7u_std.h"

GT_PTR32(void) *r7u_std_00389e38(void)
{
  s32 tmp;
  if ((r7u_data_005711c0 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_005711c0), tmp != 0)))
  {
    GT_STORE_P(r7u_ptr_005711c8 , &r7u_ptr_004bad98);
    r7u_callee_00360494(&r7u_data_005711c0);
  }
  return &r7u_ptr_005711c8;
}
