/* GT PSP EBOOT 0x003927f4 - leaf helper */
#include "r7u_std.h"

GT_PTR32(void) *r7u_std_003927f4(void)
{
  s32 tmp;
  if ((r7u_data_00571370 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00571370), tmp != 0)))
  {
    GT_STORE_P(r7u_ptr_0057137c , &r7u_ptr_004bb9c8);
    r7u_callee_00360494(&r7u_data_00571370);
  }
  return &r7u_ptr_0057137c;
}
