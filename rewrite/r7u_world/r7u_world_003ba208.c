/* GT PSP EBOOT 0x003ba208 - leaf helper */
#include "r7u_world.h"

u32 *r7u_world_003ba208(void)
{
  s32 tmp;
  if ((r7u_data_005722d8 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_005722d8), tmp != 0)))
  {
    r7u_data_00572390 = 0;
    r7u_data_0057238c = 0;
    r7u_data_00572388 = 0;
    r7u_callee_00360494(&r7u_data_005722d8);
  }
  return &r7u_data_00572388;
}
