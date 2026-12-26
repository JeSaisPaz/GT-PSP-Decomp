/* GT PSP EBOOT 0x003ba3d0 - leaf helper */
#include "r7u_world.h"

u32 *r7u_world_003ba3d0(void)
{
  s32 tmp;
  if ((r7u_data_00572340 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00572340), tmp != 0)))
  {
    r7u_data_005723fc = 0;
    r7u_data_005723f8 = 0;
    r7u_data_005723f4 = 0;
    r7u_callee_00360494(&r7u_data_00572340);
  }
  return &r7u_data_005723f4;
}
