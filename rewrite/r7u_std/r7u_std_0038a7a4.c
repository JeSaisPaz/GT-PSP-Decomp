/* GT PSP EBOOT 0x0038a7a4 - leaf helper */
#include "r7u_std.h"

u32 *r7u_std_0038a7a4(void)
{
  s32 tmp;
  if ((r7u_data_00571138 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00571138), tmp != 0)))
  {
    r7u_data_00571248 = 0;
    r7u_data_00571244 = 0;
    r7u_data_00571240 = 0;
    r7u_callee_00360494(&r7u_data_00571138);
  }
  return &r7u_data_00571240;
}
