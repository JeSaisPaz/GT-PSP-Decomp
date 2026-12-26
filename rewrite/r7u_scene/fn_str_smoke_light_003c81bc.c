/* GT PSP EBOOT 0x003c81bc - leaf helper */
#include "r7u_scene.h"

void fn_str_smoke_light_003c81bc(void)
{
  s32 tmp;
  if ((r7u_data_005722e8 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_005722e8), tmp != 0)))
  {
    r7u_callee_003c8178(&r7u_ptr_005728e4, r7u_str_0049d140, 0x498);
    GT_STORE_P(r7u_ptr_005728e4 , &r7u_ptr_004c0c58);
    r7u_callee_003c2550();
    r7u_callee_00360494(&r7u_data_005722e8);
    return;
  }
  return;
}
