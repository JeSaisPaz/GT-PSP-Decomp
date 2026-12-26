/* GT PSP EBOOT 0x0039efe8 - leaf helper */
#include "r7u_light.h"

void fn_str_spot_cutoff_0039efe8(void)
{
  s32 tmp;
  if ((r7u_data_00571428 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00571428), tmp != 0)))
  {
    r7u_callee_0039efa4(&r7u_ptr_00571d28, r7u_str_0049c290, 100);
    GT_STORE_P(r7u_ptr_00571d28 , &r7u_ptr_004bca40);
    r7u_callee_0039988c();
    r7u_callee_00360494(&r7u_data_00571428);
    return;
  }
  return;
}
