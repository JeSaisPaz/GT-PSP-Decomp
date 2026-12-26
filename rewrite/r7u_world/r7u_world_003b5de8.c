/* GT PSP EBOOT 0x003b5de8 - leaf helper */
#include "r7u_world.h"

u32 *r7u_world_003b5de8(void)
{
  s32 tmp;
  if ((r7u_data_00572050 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00572050), tmp != 0)))
  {
    r7u_data_0057208c = 0;
    r7u_data_00572088 = 0;
    r7u_data_00572084 = 0;
    r7u_callee_00360494(&r7u_data_00572050);
  }
  return &r7u_data_00572084;
}
