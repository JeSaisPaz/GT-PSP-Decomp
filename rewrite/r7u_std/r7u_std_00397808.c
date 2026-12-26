/* GT PSP EBOOT 0x00397808 - leaf helper */
#include "r7u_std.h"

u32 *r7u_std_00397808(void)
{
  s32 tmp;
  if ((r7u_data_00571790 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00571790), tmp != 0)))
  {
    r7u_data_005717fc = 0;
    r7u_data_005717f8 = 0;
    r7u_data_005717f4 = 0;
    r7u_callee_00360494(&r7u_data_00571790);
  }
  return &r7u_data_005717f4;
}
