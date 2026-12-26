/* GT PSP EBOOT 0x003b9e84 - leaf helper */
#include "r7u_world.h"

u32 *r7u_world_003b9e84(void)
{
  s32 tmp;
  if ((r7u_data_00572370 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00572370), tmp != 0)))
  {
    r7u_data_005723b4 = 0;
    r7u_data_005723b0 = 0;
    r7u_data_005723ac = 0;
    r7u_callee_00360494(&r7u_data_00572370);
  }
  return &r7u_data_005723ac;
}
