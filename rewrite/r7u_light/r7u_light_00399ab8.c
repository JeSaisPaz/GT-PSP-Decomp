/* GT PSP EBOOT 0x00399ab8 - leaf helper */
#include "r7u_light.h"

void r7u_light_00399ab8(void)
{
  R7uObj_00399ab8_tmp *tmp;
  u32 tmp2;
  if ((r7u_data_005716a8 == '\0') && ((tmp = r7u_callee2_0036041c(&r7u_data_005716a8), tmp != 0)))
  {
    tmp = r7u_callee2_00399958();
    tmp2 = r7u_callee_00397ed0();
    GT_STORE_P(tmp->f_8 , &r7u_data_0049c12c);
    tmp->f_2c = tmp2;
    tmp->f_30 = 0;
    tmp2 = r7u_callee_00399958();
    r7u_callee_00314dfc(tmp2);
    r7u_callee_00360494(&r7u_data_005716a8);
    return;
  }
  return;
}
