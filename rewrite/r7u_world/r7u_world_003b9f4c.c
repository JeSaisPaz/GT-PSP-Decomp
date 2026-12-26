/* GT PSP EBOOT 0x003b9f4c - leaf helper */
#include "r7u_world.h"

u32 *r7u_world_003b9f4c(void)
{
  s32 tmp;
  if ((r7u_data_00572360 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00572360), tmp != 0)))
  {
    r7u_data_005723cc = 0;
    r7u_data_005723c8 = 0;
    r7u_data_005723c4 = 0;
    r7u_callee_00360494(&r7u_data_00572360);
  }
  return &r7u_data_005723c4;
}
