/* GT PSP EBOOT 0x003b942c - leaf helper */
#include "r7u_world.h"

u32 *r7u_world_003b942c(void)
{
  s32 tmp;
  if ((r7u_data_00572268 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00572268), tmp != 0)))
  {
    GT_STORE_P(r7u_ptr_00572484 , &r7u_data_0048647c);
    r7u_data_00572488 = 0;
    r7u_data_00572480 = 0;
    r7u_callee_00314e40(&r7u_data_00572480);
    r7u_callee_00360494(&r7u_data_00572268);
  }
  return &r7u_data_00572480;
}
