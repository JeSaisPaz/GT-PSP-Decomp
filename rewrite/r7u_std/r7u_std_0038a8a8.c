/* GT PSP EBOOT 0x0038a8a8 - leaf helper */
#include "r7u_std.h"

GT_PTR32(void) *r7u_std_0038a8a8(void)
{
  s32 tmp;
  if ((r7u_data_00571220 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00571220), tmp != 0)))
  {
    GT_STORE_P(r7u_ptr_0057125c , &r7u_ptr_004bb338);
    r7u_callee_00360494(&r7u_data_00571220);
  }
  return &r7u_ptr_0057125c;
}
