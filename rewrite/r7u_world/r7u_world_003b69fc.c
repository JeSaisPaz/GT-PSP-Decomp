/* GT PSP EBOOT 0x003b69fc - leaf helper */
#include "r7u_world.h"

GT_PTR32(void) *r7u_world_003b69fc(void)
{
  s32 tmp;
  if ((r7u_data_00572140 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00572140), tmp != 0)))
  {
    GT_STORE_P(r7u_ptr_0057214c , &r7u_ptr_004c0090);
    r7u_callee_00360494(&r7u_data_00572140);
  }
  return &r7u_ptr_0057214c;
}
