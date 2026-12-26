/* GT PSP EBOOT 0x003b8fbc - leaf helper */
#include "r7u_world.h"

GT_PTR32(void) *r7u_world_003b8fbc(void)
{
  s32 tmp;
  if ((r7u_data_005721b0 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_005721b0), tmp != 0)))
  {
    GT_STORE_P(r7u_ptr_00572448 , &r7u_ptr_004c03a0);
    r7u_callee_00360494(&r7u_data_005721b0);
  }
  return &r7u_ptr_00572448;
}
