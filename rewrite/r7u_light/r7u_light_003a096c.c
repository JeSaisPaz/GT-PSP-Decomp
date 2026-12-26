/* GT PSP EBOOT 0x003a096c - leaf helper */
#include "r7u_light.h"

GT_PTR32(void) *r7u_light_003a096c(void)
{
  s32 tmp;
  if ((r7u_data_00571e08 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00571e08), tmp != 0)))
  {
    GT_STORE_P(r7u_ptr_00571e10 , &r7u_ptr_004bd270);
    r7u_callee_00360494(&r7u_data_00571e08);
  }
  return &r7u_ptr_00571e10;
}
