/* GT PSP EBOOT 0x00389d3c - leaf helper */
#include "r7u_std.h"

GT_PTR32(void) *r7u_std_00389d3c(void)
{
  s32 tmp;
  if ((r7u_data_005711b0 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_005711b0), tmp != 0)))
  {
    GT_STORE_P(r7u_ptr_005711b8 , &r7u_ptr_004bad68);
    r7u_callee_00360494(&r7u_data_005711b0);
  }
  return &r7u_ptr_005711b8;
}
