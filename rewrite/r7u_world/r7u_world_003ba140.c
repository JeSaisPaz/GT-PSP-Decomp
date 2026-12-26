/* GT PSP EBOOT 0x003ba140 - leaf helper */
#include "r7u_world.h"

u32 *r7u_world_003ba140(void)
{
  s32 tmp;
  if ((r7u_data_00572378 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00572378), tmp != 0)))
  {
    r7u_data_005723a8 = 0;
    r7u_data_005723a4 = 0;
    r7u_data_005723a0 = 0;
    r7u_callee_00360494(&r7u_data_00572378);
  }
  return &r7u_data_005723a0;
}
