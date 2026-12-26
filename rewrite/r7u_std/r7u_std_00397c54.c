/* GT PSP EBOOT 0x00397c54 - leaf helper */
#include "r7u_std.h"

u32 *r7u_std_00397c54(void)
{
  s32 tmp;
  if ((r7u_data_00571290 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00571290), tmp != 0)))
  {
    r7u_data_00571880 = 0;
    r7u_data_0057187c = 0;
    r7u_data_00571878 = 0;
    r7u_callee_00360494(&r7u_data_00571290);
  }
  return &r7u_data_00571878;
}
