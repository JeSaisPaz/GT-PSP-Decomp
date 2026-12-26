/* GT PSP EBOOT 0x0039786c - leaf helper */
#include "r7u_std.h"

u32 *r7u_std_0039786c(void)
{
  s32 tmp;
  if ((r7u_data_00571708 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00571708), tmp != 0)))
  {
    r7u_data_00571808 = 0;
    r7u_data_00571804 = 0;
    r7u_data_00571800 = 0;
    r7u_callee_00360494(&r7u_data_00571708);
  }
  return &r7u_data_00571800;
}
