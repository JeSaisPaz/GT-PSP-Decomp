/* GT PSP EBOOT 0x003b6094 - leaf helper */
#include "r7u_world.h"

void r7u_world_003b6094(void)
{
  s32 tmp;
  if ((r7u_data_00572060 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00572060), tmp != 0)))
  {
    r7u_callee_003b576c(&r7u_ptr_00572100, &r7u_data_0049cbb8, 0);
    r7u_data_00572110 = 4;
    GT_STORE_P(r7u_ptr_00572100 , &r7u_ptr_004bfd30);
    r7u_callee_003b57b0();
    r7u_callee_00360494(&r7u_data_00572060);
    return;
  }
  return;
}
