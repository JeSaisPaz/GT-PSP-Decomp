/* GT PSP EBOOT 0x003b8f3c - leaf helper */
#include "r7u_world.h"

u32 *r7u_world_003b8f3c(void)
{
  s32 tmp;
  if ((r7u_data_005722c0 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_005722c0), tmp != 0)))
  {
    r7u_data_00572444 = 0;
    r7u_data_00572440 = 0;
    r7u_data_0057243c = 0;
    r7u_callee_00360494(&r7u_data_005722c0);
  }
  return &r7u_data_0057243c;
}
