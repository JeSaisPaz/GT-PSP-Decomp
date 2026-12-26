/* GT PSP EBOOT 0x003b7880 - leaf helper */
#include "r7u_world.h"

GT_PTR32(void) *r7u_world_003b7880(void)
{
  s32 tmp;
  if ((r7u_data_00572150 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00572150), tmp != 0)))
  {
    GT_STORE_P(r7u_ptr_00572158 , &r7u_ptr_004c00e0);
    r7u_callee_00360494(&r7u_data_00572150);
  }
  return &r7u_ptr_00572158;
}
