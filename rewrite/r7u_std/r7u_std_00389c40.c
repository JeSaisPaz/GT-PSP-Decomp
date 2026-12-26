/* GT PSP EBOOT 0x00389c40 - leaf helper */
#include "r7u_std.h"

GT_PTR32(void) *r7u_std_00389c40(void)
{
  s32 tmp;
  if ((r7u_data_005711a0 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_005711a0), tmp != 0)))
  {
    GT_STORE_P(r7u_ptr_005711a8 , &r7u_ptr_004bac38);
    r7u_callee_00360494(&r7u_data_005711a0);
  }
  return &r7u_ptr_005711a8;
}
