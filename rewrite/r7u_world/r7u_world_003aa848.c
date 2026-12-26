/* GT PSP EBOOT 0x003aa848 - leaf helper */
#include "r7u_world.h"

GT_PTR32(void) *r7u_world_003aa848(void)
{
  s32 tmp;
  if ((r7u_data_00571f38 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00571f38), tmp != 0)))
  {
    GT_STORE_P(r7u_ptr_00571f40 , &r7u_ptr_004beea8);
    r7u_callee_00360494(&r7u_data_00571f38);
  }
  return &r7u_ptr_00571f40;
}
