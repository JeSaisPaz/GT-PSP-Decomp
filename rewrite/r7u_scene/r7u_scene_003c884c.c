/* GT PSP EBOOT 0x003c884c - leaf helper */
#include "r7u_scene.h"

void r7u_scene_003c884c(void)
{
  s32 tmp;
  if ((r7u_data_00572320 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00572320), tmp != 0)))
  {
    r7u_callee_003c8808(&r7u_ptr_00572954, r7u_str_0049d108, 0x424);
    GT_STORE_P(r7u_ptr_00572954 , &r7u_ptr_004c0a28);
    r7u_callee_003c2550();
    r7u_callee_00360494(&r7u_data_00572320);
    return;
  }
  return;
}
