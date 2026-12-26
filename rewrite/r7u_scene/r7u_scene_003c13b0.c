/* GT PSP EBOOT 0x003c13b0 - leaf helper */
#include "r7u_scene.h"

void r7u_scene_003c13b0(void)
{
  s32 tmp;
  if ((r7u_data_005721e0 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_005721e0), tmp != 0)))
  {
    r7u_callee_003c136c(&r7u_ptr_00572720, &r7u_data_0049ce04, 4);
    GT_STORE_P(r7u_ptr_00572720 , &r7u_ptr_004c0d68);
    r7u_callee_003c1250();
    r7u_callee_00360494(&r7u_data_005721e0);
    return;
  }
  return;
}
