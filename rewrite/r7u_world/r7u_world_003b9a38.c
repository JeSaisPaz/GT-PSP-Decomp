/* GT PSP EBOOT 0x003b9a38 - leaf helper */
#include "r7u_world.h"

u32 *r7u_world_003b9a38(void)
{
  s32 tmp;
  if ((r7u_data_00572380 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00572380), tmp != 0)))
  {
    r7u_data_0057239c = 0;
    r7u_data_00572398 = 0;
    r7u_data_00572394 = 0;
    r7u_callee_00360494(&r7u_data_00572380);
  }
  return &r7u_data_00572394;
}
