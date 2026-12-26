/* GT PSP EBOOT 0x003c1550 - leaf helper */
#include "r7u_scene.h"

void fn_str_constant_003c1550(void)
{
  s32 tmp;
  if ((r7u_data_005721d0 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_005721d0), tmp != 0)))
  {
    r7u_callee_003c150c(&r7u_ptr_00572740, r7u_str_0049ce10, 0xc);
    GT_STORE_P(r7u_ptr_00572740 , &r7u_ptr_004c0e08);
    r7u_callee_003c1250();
    r7u_callee_00360494(&r7u_data_005721d0);
    return;
  }
  return;
}
