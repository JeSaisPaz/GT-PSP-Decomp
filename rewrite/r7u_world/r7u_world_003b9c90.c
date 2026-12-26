/* GT PSP EBOOT 0x003b9c90 - leaf helper */
#include "r7u_world.h"

u32 *r7u_world_003b9c90(void)
{
  s32 tmp;
  if ((r7u_data_00572338 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00572338), tmp != 0)))
  {
    r7u_data_00572408 = 0;
    r7u_data_00572404 = 0;
    r7u_data_00572400 = 0;
    r7u_callee_00360494(&r7u_data_00572338);
  }
  return &r7u_data_00572400;
}
