/* GT PSP EBOOT 0x003b6984 - leaf helper */
#include "r7u_world.h"

GT_PTR32(void) *r7u_world_003b6984(void)
{
  s32 tmp;
  if ((r7u_data_00572138 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00572138), tmp != 0)))
  {
    GT_STORE_P(r7u_ptr_00572148 , &r7u_ptr_004c0060);
    r7u_callee_00360494(&r7u_data_00572138);
  }
  return &r7u_ptr_00572148;
}
