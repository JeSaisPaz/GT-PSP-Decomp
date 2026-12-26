/* GT PSP EBOOT 0x003b8ed8 - leaf helper */
#include "r7u_world.h"

u32 *r7u_world_003b8ed8(void)
{
  s32 tmp;
  if ((r7u_data_005722b0 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_005722b0), tmp != 0)))
  {
    r7u_data_00572438 = 0;
    r7u_data_00572434 = 0;
    r7u_data_00572430 = 0;
    r7u_callee_00360494(&r7u_data_005722b0);
  }
  return &r7u_data_00572430;
}
