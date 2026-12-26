/* GT PSP EBOOT 0x003936c4 - leaf helper */
#include "r7u_std.h"

GT_PTR32(void) *r7u_std_003936c4(void)
{
  s32 tmp;
  if ((r7u_data_005713c8 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_005713c8), tmp != 0)))
  {
    GT_STORE_P(r7u_ptr_005713d0 , &r7u_ptr_004bbac0);
    r7u_callee_00360494(&r7u_data_005713c8);
  }
  return &r7u_ptr_005713d0;
}
