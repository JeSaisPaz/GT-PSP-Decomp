/* GT PSP EBOOT 0x003c80cc - leaf helper */
#include "r7u_scene.h"

void r7u_scene_003c80cc(void)
{
  s32 tmp;
  if ((r7u_data_005722e0 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_005722e0), tmp != 0)))
  {
    r7u_callee_003c8088(&r7u_ptr_005728d4, r7u_str_0049d138, 0x49c);
    GT_STORE_P(r7u_ptr_005728d4 , &r7u_ptr_004c0e58);
    r7u_callee_003c2550();
    r7u_callee_00360494(&r7u_data_005722e0);
    return;
  }
  return;
}
