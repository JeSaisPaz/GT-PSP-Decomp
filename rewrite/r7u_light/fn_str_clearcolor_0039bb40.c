/* GT PSP EBOOT 0x0039bb40 - leaf helper */
#include "r7u_light.h"

void fn_str_clearcolor_0039bb40(void)
{
  s32 tmp;
  if ((r7u_data_005714b0 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_005714b0), tmp != 0)))
  {
    r7u_callee_0039bafc(&r7u_ptr_00571bac, r7u_str_0049c18c, 0);
    GT_STORE_P(r7u_ptr_00571bac , &r7u_ptr_004bcda0);
    r7u_callee_003991f0();
    r7u_callee_00360494(&r7u_data_005714b0);
    return;
  }
  return;
}
