/* GT PSP EBOOT 0x003b9dbc - leaf helper */
#include "r7u_world.h"

u32 *r7u_world_003b9dbc(void)
{
  s32 tmp;
  if ((r7u_data_005722b8 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_005722b8), tmp != 0)))
  {
    r7u_data_0057242c = 0;
    r7u_data_00572428 = 0;
    r7u_data_00572424 = 0;
    r7u_callee_00360494(&r7u_data_005722b8);
  }
  return &r7u_data_00572424;
}
