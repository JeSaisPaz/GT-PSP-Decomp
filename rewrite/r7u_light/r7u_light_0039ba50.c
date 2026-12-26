/* GT PSP EBOOT 0x0039ba50 - leaf helper */
#include "r7u_light.h"

void r7u_light_0039ba50(void)
{
  s32 tmp;
  if ((r7u_data_00571448 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00571448), tmp != 0)))
  {
    r7u_callee_0039ba0c(&r7u_ptr_00571b9c, r7u_str_0049c184, 0x3ec);
    GT_STORE_P(r7u_ptr_00571b9c , &r7u_ptr_004bcef8);
    r7u_callee_0039a3b8();
    r7u_callee_00360494(&r7u_data_00571448);
    return;
  }
  return;
}
