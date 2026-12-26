/* GT PSP EBOOT 0x003b5078 - leaf helper */
#include "r7u_world.h"

GT_PTR32(void) *r7u_world_003b5078(void)
{
  s32 tmp;
  if ((r7u_data_00572008 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00572008), tmp != 0)))
  {
    GT_STORE_P(r7u_ptr_00572010 , &r7u_ptr_004bfb78);
    r7u_callee_00360494(&r7u_data_00572008);
  }
  return &r7u_ptr_00572010;
}
