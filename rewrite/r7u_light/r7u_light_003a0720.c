/* GT PSP EBOOT 0x003a0720 - leaf helper */
#include "r7u_light.h"

GT_PTR32(void) *r7u_light_003a0720(void)
{
  s32 tmp;
  if ((r7u_data_00571df8 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00571df8), tmp != 0)))
  {
    GT_STORE_P(r7u_ptr_00571e00 , &r7u_ptr_004bd198);
    r7u_callee_00360494(&r7u_data_00571df8);
  }
  return &r7u_ptr_00571e00;
}
