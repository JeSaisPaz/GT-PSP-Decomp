/* GT PSP EBOOT 0x00397bf0 - leaf helper */
#include "r7u_std.h"

u32 *r7u_std_00397bf0(void)
{
  s32 tmp;
  if ((r7u_data_005717b8 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_005717b8), tmp != 0)))
  {
    r7u_data_00571874 = 0;
    r7u_data_00571870 = 0;
    r7u_data_0057186c = 0;
    r7u_callee_00360494(&r7u_data_005717b8);
  }
  return &r7u_data_0057186c;
}
