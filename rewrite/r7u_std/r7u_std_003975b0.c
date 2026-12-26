/* GT PSP EBOOT 0x003975b0 - leaf helper */
#include "r7u_std.h"

u32 *r7u_std_003975b0(void)
{
  s32 tmp;
  if ((r7u_data_00571798 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00571798), tmp != 0)))
  {
    r7u_data_005717e4 = 0;
    r7u_data_005717e0 = 0;
    r7u_data_005717dc = 0;
    r7u_callee_00360494(&r7u_data_00571798);
  }
  return &r7u_data_005717dc;
}
