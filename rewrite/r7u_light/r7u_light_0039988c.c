/* GT PSP EBOOT 0x0039988c - leaf helper */
#include "r7u_light.h"

void r7u_light_0039988c(void)
{
  R7uObj_0039988c_tmp *tmp;
  u32 tmp2;
  if ((r7u_data_005716a0 == '\0') && ((tmp = r7u_callee2_0036041c(&r7u_data_005716a0), tmp != 0)))
  {
    tmp = r7u_callee2_00399714();
    tmp2 = r7u_callee_00397ed0();
    GT_STORE_P(tmp->f_8 , r7u_str_0049c124);
    tmp->f_2c = tmp2;
    tmp->f_30 = 0;
    tmp2 = r7u_callee_00399714();
    r7u_callee_00314dfc(tmp2);
    r7u_callee_00360494(&r7u_data_005716a0);
    return;
  }
  return;
}
