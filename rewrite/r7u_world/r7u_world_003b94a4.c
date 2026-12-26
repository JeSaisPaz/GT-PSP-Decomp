/* GT PSP EBOOT 0x003b94a4 - leaf helper */
#include "r7u_world.h"

u32 *r7u_world_003b94a4(void)
{
  s32 tmp;
  if ((r7u_data_00572270 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00572270), tmp != 0)))
  {
    GT_STORE_P(r7u_ptr_00572490 , &r7u_data_0048647c);
    r7u_data_00572494 = 0;
    r7u_data_0057248c = 0;
    r7u_callee_00314e40(&r7u_data_0057248c);
    r7u_callee_00360494(&r7u_data_00572270);
  }
  return &r7u_data_0057248c;
}
