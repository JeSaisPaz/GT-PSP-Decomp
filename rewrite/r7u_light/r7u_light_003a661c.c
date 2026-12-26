/* GT PSP EBOOT 0x003a661c - leaf helper */
#include "r7u_light.h"

GT_PTR32(void) *r7u_light_003a661c(void)
{
  s32 tmp;
  if ((r7u_data_00571e70 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00571e70), tmp != 0)))
  {
    GT_STORE_P(r7u_ptr_00571e80 , &r7u_ptr_004bdb18);
    r7u_callee_00360494(&r7u_data_00571e70);
  }
  return &r7u_ptr_00571e80;
}
