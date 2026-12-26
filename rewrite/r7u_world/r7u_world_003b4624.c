/* GT PSP EBOOT 0x003b4624 - leaf helper */
#include "r7u_world.h"

GT_PTR32(void) *r7u_world_003b4624(void)
{
  s32 tmp;
  if ((r7u_data_00571fe8 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00571fe8), tmp != 0)))
  {
    GT_STORE_P(r7u_ptr_00571ff0 , &r7u_ptr_004bf748);
    r7u_callee_00360494(&r7u_data_00571fe8);
  }
  return &r7u_ptr_00571ff0;
}
