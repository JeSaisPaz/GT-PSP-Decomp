/* GT PSP EBOOT 0x0039b960 - leaf helper */
#include "r7u_light.h"

void fn_str_clearbeforemakeenvmap_0039b960(void)
{
  s32 tmp;
  if ((r7u_data_005714a8 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_005714a8), tmp != 0)))
  {
    r7u_callee_0039b91c(&r7u_ptr_00571b8c, r7u_str_0049c16c, 0xc);
    GT_STORE_P(r7u_ptr_00571b8c , &r7u_ptr_004bce60);
    r7u_callee_003991f0();
    r7u_callee_00360494(&r7u_data_005714a8);
    return;
  }
  return;
}
