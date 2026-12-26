/* GT PSP EBOOT 0x003b61dc - leaf helper */
#include "r7u_world.h"

void r7u_world_003b61dc(void)
{
  s32 tmp;
  if ((r7u_data_00572058 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00572058), tmp != 0)))
  {
    r7u_callee_003b5980(&r7u_ptr_00572114, r7u_str_0049cbc0, 0);
    GT_STORE_P(r7u_ptr_00572114 , &r7u_ptr_004bfc70);
    r7u_callee_003b59c4();
    r7u_callee_00360494(&r7u_data_00572058);
    return;
  }
  return;
}
