/* GT PSP EBOOT 0x00397a60 - leaf helper */
#include "r7u_std.h"

u32 *r7u_std_00397a60(void)
{
  s32 tmp;
  if ((r7u_data_005717c0 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_005717c0), tmp != 0)))
  {
    r7u_data_00571844 = 0;
    r7u_data_00571840 = 0;
    r7u_data_0057183c = 0;
    r7u_callee_00360494(&r7u_data_005717c0);
  }
  return &r7u_data_0057183c;
}
