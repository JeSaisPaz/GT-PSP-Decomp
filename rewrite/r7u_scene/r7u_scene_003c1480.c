/* GT PSP EBOOT 0x003c1480 - leaf helper */
#include "r7u_scene.h"

void r7u_scene_003c1480(void)
{
  s32 tmp;
  if ((r7u_data_005721d8 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_005721d8), tmp != 0)))
  {
    r7u_callee_003c143c(&r7u_ptr_00572730, &r7u_data_0049ce08, 8);
    GT_STORE_P(r7u_ptr_00572730 , &r7u_ptr_004c0db8);
    r7u_callee_003c1250();
    r7u_callee_00360494(&r7u_data_005721d8);
    return;
  }
  return;
}
