/* GT PSP EBOOT 0x003978d0 - leaf helper */
#include "r7u_std.h"

u32 *r7u_std_003978d0(void)
{
  s32 tmp;
  if ((r7u_data_00571780 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00571780), tmp != 0)))
  {
    r7u_data_00571814 = 0;
    r7u_data_00571810 = 0;
    r7u_data_0057180c = 0;
    r7u_callee_00360494(&r7u_data_00571780);
  }
  return &r7u_data_0057180c;
}
