/* GT PSP EBOOT 0x003a7840 - leaf helper */
#include "r7u_light.h"

GT_PTR32(void) *r7u_light_003a7840(void)
{
  s32 tmp;
  if ((r7u_data_00571e88 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00571e88), tmp != 0)))
  {
    GT_STORE_P(r7u_ptr_00571e90 , &r7u_ptr_004bdd18);
    r7u_callee_00360494(&r7u_data_00571e88);
  }
  return &r7u_ptr_00571e90;
}
