/* GT PSP EBOOT 0x003b5194 - leaf helper */
#include "r7u_world.h"

u32 *r7u_world_003b5194(void)
{
  s32 tmp;
  if ((r7u_data_00572030 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00572030), tmp != 0)))
  {
    GT_STORE_P(r7u_ptr_0057206c , &r7u_data_0048621c);
    r7u_data_00572070 = 0;
    r7u_data_00572068 = 0;
    r7u_callee_00314e40(&r7u_data_00572068);
    r7u_callee_00360494(&r7u_data_00572030);
  }
  return &r7u_data_00572068;
}
