/* GT PSP EBOOT 0x0038a920 - leaf helper */
#include "r7u_std.h"

GT_PTR32(void) *r7u_std_0038a920(void)
{
  s32 tmp;
  if ((r7u_data_00571228 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00571228), tmp != 0)))
  {
    GT_STORE_P(r7u_ptr_00571260 , &r7u_ptr_004bb598);
    r7u_callee_00360494(&r7u_data_00571228);
  }
  return &r7u_ptr_00571260;
}
