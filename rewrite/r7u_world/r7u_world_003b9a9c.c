/* GT PSP EBOOT 0x003b9a9c - leaf helper */
#include "r7u_world.h"

u32 *r7u_world_003b9a9c(void)
{
  s32 tmp;
  if ((r7u_data_00572358 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00572358), tmp != 0)))
  {
    r7u_data_005723d8 = 0;
    r7u_data_005723d4 = 0;
    r7u_data_005723d0 = 0;
    r7u_callee_00360494(&r7u_data_00572358);
  }
  return &r7u_data_005723d0;
}
