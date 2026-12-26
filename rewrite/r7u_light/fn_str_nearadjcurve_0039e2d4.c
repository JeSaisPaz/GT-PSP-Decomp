/* GT PSP EBOOT 0x0039e2d4 - leaf helper */
#include "r7u_light.h"

void fn_str_nearadjcurve_0039e2d4(void)
{
  s32 tmp;
  if ((r7u_data_00571530 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00571530), tmp != 0)))
  {
    r7u_callee_0039e290(&r7u_ptr_00571cd8, r7u_str_0049c230, 4);
    GT_STORE_P(r7u_ptr_00571cd8 , &r7u_ptr_004bc370);
    r7u_callee_00399ce4();
    r7u_callee_00360494(&r7u_data_00571530);
    return;
  }
  return;
}
