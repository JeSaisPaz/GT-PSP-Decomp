/* GT PSP EBOOT 0x00397ed0 - leaf helper */
#include "r7u_std.h"

u32 *r7u_std_00397ed0(void)
{
  s32 tmp;
  if ((r7u_data_00571558 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00571558), tmp != 0)))
  {
    GT_STORE_P(r7u_ptr_005718d4 , &r7u_data_00485848);
    r7u_data_005718d8 = 0;
    r7u_data_005718d0 = 0;
    r7u_callee_00314e40(&r7u_data_005718d0);
    r7u_callee_00360494(&r7u_data_00571558);
  }
  return &r7u_data_005718d0;
}
