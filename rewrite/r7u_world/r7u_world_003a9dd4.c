/* GT PSP EBOOT 0x003a9dd4 - leaf helper */
#include "r7u_world.h"

GT_PTR32(void) *r7u_world_003a9dd4(void)
{
  s32 tmp;
  if ((r7u_data_00571f18 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00571f18), tmp != 0)))
  {
    GT_STORE_P(r7u_ptr_00571f20 , &r7u_ptr_004be8b0);
    r7u_callee_00360494(&r7u_data_00571f18);
  }
  return &r7u_ptr_00571f20;
}
