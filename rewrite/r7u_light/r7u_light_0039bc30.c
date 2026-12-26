/* GT PSP EBOOT 0x0039bc30 - leaf helper */
#include "r7u_light.h"

void r7u_light_0039bc30(void)
{
  s32 tmp;
  if ((r7u_data_00571678 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00571678), tmp != 0)))
  {
    r7u_callee_0039bbec(&r7u_ptr_00571bbc, &r7u_data_0049c198, 0);
    r7u_data_00571bcc = 3;
    GT_STORE_P(r7u_ptr_00571bbc , &r7u_ptr_004bcce0);
    r7u_callee_0039941c();
    r7u_callee_00360494(&r7u_data_00571678);
    return;
  }
  return;
}
