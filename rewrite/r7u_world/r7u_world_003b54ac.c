/* GT PSP EBOOT 0x003b54ac - leaf helper */
#include "r7u_world.h"

u32 *r7u_world_003b54ac(void)
{
  s32 tmp;
  if ((r7u_data_00572048 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00572048), tmp != 0)))
  {
    r7u_data_00572080 = 0;
    r7u_data_0057207c = 0;
    r7u_data_00572078 = 0;
    r7u_callee_00360494(&r7u_data_00572048);
  }
  return &r7u_data_00572078;
}
