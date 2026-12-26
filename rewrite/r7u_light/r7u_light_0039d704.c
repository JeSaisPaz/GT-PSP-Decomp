/* GT PSP EBOOT 0x0039d704 - leaf helper */
#include "r7u_light.h"

void r7u_light_0039d704(void)
{
  s32 tmp;
  if ((r7u_data_00571648 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00571648), tmp != 0)))
  {
    r7u_callee_0039bfd0(&r7u_ptr_00571c34, &r7u_data_0049c1cc, 0);
    r7u_data_00571c44 = 4;
    GT_STORE_P(r7u_ptr_00571c34 , &r7u_ptr_004bc5a0);
    r7u_callee_00399ab8();
    r7u_callee_00360494(&r7u_data_00571648);
    return;
  }
  return;
}
