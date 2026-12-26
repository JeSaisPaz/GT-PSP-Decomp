/* GT PSP EBOOT 0x003977a4 - leaf helper */
#include "r7u_std.h"

u32 *r7u_std_003977a4(void)
{
  s32 tmp;
  if ((r7u_data_005717c8 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_005717c8), tmp != 0)))
  {
    r7u_data_005717f0 = 0;
    r7u_data_005717ec = 0;
    r7u_data_005717e8 = 0;
    r7u_callee_00360494(&r7u_data_005717c8);
  }
  return &r7u_data_005717e8;
}
