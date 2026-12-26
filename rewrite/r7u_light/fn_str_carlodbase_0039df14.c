/* GT PSP EBOOT 0x0039df14 - leaf helper */
#include "r7u_light.h"

void fn_str_carlodbase_0039df14(void)
{
  s32 tmp;
  if ((r7u_data_00571510 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00571510), tmp != 0)))
  {
    r7u_callee_0039ded0(&r7u_ptr_00571c98, r7u_str_0049c208, 0x14);
    GT_STORE_P(r7u_ptr_00571c98 , &r7u_ptr_004bc4b0);
    r7u_callee_00399ce4();
    r7u_callee_00360494(&r7u_data_00571510);
    return;
  }
  return;
}
