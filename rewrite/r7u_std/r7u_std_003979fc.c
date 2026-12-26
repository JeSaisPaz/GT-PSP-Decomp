/* GT PSP EBOOT 0x003979fc - leaf helper */
#include "r7u_std.h"

u32 *r7u_std_003979fc(void)
{
  s32 tmp;
  if ((r7u_data_00571768 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00571768), tmp != 0)))
  {
    r7u_data_00571838 = 0;
    r7u_data_00571834 = 0;
    r7u_data_00571830 = 0;
    r7u_callee_00360494(&r7u_data_00571768);
  }
  return &r7u_data_00571830;
}
