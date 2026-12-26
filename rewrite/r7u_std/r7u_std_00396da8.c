/* GT PSP EBOOT 0x00396da8 - leaf helper */
#include "r7u_std.h"

u32 *r7u_std_00396da8(void)
{
  s32 tmp;
  if ((r7u_data_00571628 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00571628), tmp != 0)))
  {
    GT_STORE_P(r7u_ptr_005717d4 , &r7u_data_00485848);
    r7u_data_005717d8 = 0;
    r7u_data_005717d0 = 0;
    r7u_callee_00314e40(&r7u_data_005717d0);
    r7u_callee_00360494(&r7u_data_00571628);
  }
  return &r7u_data_005717d0;
}
