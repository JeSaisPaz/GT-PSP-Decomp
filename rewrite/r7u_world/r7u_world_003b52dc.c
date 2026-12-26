/* GT PSP EBOOT 0x003b52dc - leaf helper */
#include "r7u_world.h"

GT_PTR32(void) *r7u_world_003b52dc(void)
{
  s32 tmp;
  if ((r7u_data_00572018 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00572018), tmp != 0)))
  {
    GT_STORE_P(r7u_ptr_00572074 , &r7u_ptr_004bfc28);
    r7u_callee_00360494(&r7u_data_00572018);
  }
  return &r7u_ptr_00572074;
}
