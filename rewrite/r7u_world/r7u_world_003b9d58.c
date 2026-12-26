/* GT PSP EBOOT 0x003b9d58 - leaf helper */
#include "r7u_world.h"

u32 *r7u_world_003b9d58(void)
{
  s32 tmp;
  if ((r7u_data_00572350 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00572350), tmp != 0)))
  {
    r7u_data_005723e4 = 0;
    r7u_data_005723e0 = 0;
    r7u_data_005723dc = 0;
    r7u_callee_00360494(&r7u_data_00572350);
  }
  return &r7u_data_005723dc;
}
