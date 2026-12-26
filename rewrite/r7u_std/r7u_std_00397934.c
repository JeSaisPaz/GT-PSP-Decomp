/* GT PSP EBOOT 0x00397934 - leaf helper */
#include "r7u_std.h"

u32 *r7u_std_00397934(void)
{
  s32 tmp;
  if ((r7u_data_00571778 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00571778), tmp != 0)))
  {
    r7u_data_00571820 = 0;
    r7u_data_0057181c = 0;
    r7u_data_00571818 = 0;
    r7u_callee_00360494(&r7u_data_00571778);
  }
  return &r7u_data_00571818;
}
