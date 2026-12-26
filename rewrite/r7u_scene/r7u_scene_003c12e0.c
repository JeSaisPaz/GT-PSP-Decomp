/* GT PSP EBOOT 0x003c12e0 - leaf helper */
#include "r7u_scene.h"

void r7u_scene_003c12e0(void)
{
  s32 tmp;
  if ((r7u_data_005721e8 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_005721e8), tmp != 0)))
  {
    r7u_callee_003c120c(&r7u_ptr_00572710, &r7u_data_0049cdfc, 0);
    GT_STORE_P(r7u_ptr_00572710 , &r7u_ptr_004c0ca8);
    r7u_callee_003c1250();
    r7u_callee_00360494(&r7u_data_005721e8);
    return;
  }
  return;
}
