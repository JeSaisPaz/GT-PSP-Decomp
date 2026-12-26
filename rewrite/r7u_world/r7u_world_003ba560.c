/* GT PSP EBOOT 0x003ba560 - leaf helper */
#include "r7u_world.h"

u32 *r7u_world_003ba560(void)
{
  s32 tmp;
  if ((r7u_data_005722c8 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_005722c8), tmp != 0)))
  {
    r7u_data_00572420 = 0;
    r7u_data_0057241c = 0;
    r7u_data_00572418 = 0;
    r7u_callee_00360494(&r7u_data_005722c8);
  }
  return &r7u_data_00572418;
}
