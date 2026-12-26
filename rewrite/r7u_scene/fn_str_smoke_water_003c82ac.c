/* GT PSP EBOOT 0x003c82ac - leaf helper */
#include "r7u_scene.h"

void fn_str_smoke_water_003c82ac(void)
{
  s32 tmp;
  if ((r7u_data_005722f0 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_005722f0), tmp != 0)))
  {
    r7u_callee_003c8268(&r7u_ptr_005728f4, r7u_str_0049d14c, 0x488);
    GT_STORE_P(r7u_ptr_005728f4 , &r7u_ptr_004c0c08);
    r7u_callee_003c2550();
    r7u_callee_00360494(&r7u_data_005722f0);
    return;
  }
  return;
}
