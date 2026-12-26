/* GT PSP EBOOT 0x003b8c80 - leaf helper */
#include "r7u_world.h"

u32 *r7u_world_003b8c80(void)
{
  s32 tmp;
  if ((r7u_data_00572348 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00572348), tmp != 0)))
  {
    r7u_data_005723f0 = 0;
    r7u_data_005723ec = 0;
    r7u_data_005723e8 = 0;
    r7u_callee_00360494(&r7u_data_00572348);
  }
  return &r7u_data_005723e8;
}
