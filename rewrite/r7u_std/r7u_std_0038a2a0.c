/* GT PSP EBOOT 0x0038a2a0 - leaf helper */
#include "r7u_std.h"

GT_PTR32(void) *r7u_std_0038a2a0(void)
{
  s32 tmp;
  if ((r7u_data_005711f0 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_005711f0), tmp != 0)))
  {
    GT_STORE_P(r7u_ptr_005711f8 , &r7u_ptr_004bb308);
    r7u_callee_00360494(&r7u_data_005711f0);
  }
  return &r7u_ptr_005711f8;
}
