/* GT PSP EBOOT 0x003c1b70 - leaf helper */
#include "r7u_scene.h"

void r7u_scene_003c1b70(void)
{
  s32 tmp;
  if ((r7u_data_00572280 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00572280), tmp != 0)))
  {
    r7u_callee_003c1a9c(&r7u_ptr_00572788, &r7u_data_0049ce48, 0);
    r7u_data_00572798 = 4;
    GT_STORE_P(r7u_ptr_00572788 , &r7u_ptr_004c0918);
    r7u_callee_003c1ae0();
    r7u_callee_00360494(&r7u_data_00572280);
    return;
  }
  return;
}
