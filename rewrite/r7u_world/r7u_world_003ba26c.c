/* GT PSP EBOOT 0x003ba26c - leaf helper */
#include "r7u_world.h"

u32 *r7u_world_003ba26c(void)
{
  s32 tmp;
  if ((r7u_data_005722d0 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_005722d0), tmp != 0)))
  {
    r7u_data_00572414 = 0;
    r7u_data_00572410 = 0;
    r7u_data_0057240c = 0;
    r7u_callee_00360494(&r7u_data_005722d0);
  }
  return &r7u_data_0057240c;
}
