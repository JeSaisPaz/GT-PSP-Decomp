/* GT PSP EBOOT 0x003a93b0 - leaf helper */
#include "r7u_world.h"

GT_PTR32(void) *r7u_world_003a93b0(void)
{
  s32 tmp;
  if ((r7u_data_00571ef8 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00571ef8), tmp != 0)))
  {
    GT_STORE_P(r7u_ptr_00571f00 , &r7u_ptr_004be3f0);
    r7u_callee_00360494(&r7u_data_00571ef8);
  }
  return &r7u_ptr_00571f00;
}
