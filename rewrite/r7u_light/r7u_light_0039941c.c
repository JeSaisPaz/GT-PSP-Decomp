/* GT PSP EBOOT 0x0039941c - leaf helper */
#include "r7u_light.h"

void r7u_light_0039941c(void)
{
  R7uObj_0039941c_tmp *tmp;
  u32 tmp2;
  if ((r7u_data_00571700 == '\0') && ((tmp = r7u_callee2_0036041c(&r7u_data_00571700), tmp != 0)))
  {
    tmp = r7u_callee2_003992bc();
    tmp2 = r7u_callee_00396da8();
    GT_STORE_P(tmp->f_8 , r7u_str_0049c110);
    tmp->f_2c = tmp2;
    tmp->f_30 = 0;
    tmp2 = r7u_callee_003992bc();
    r7u_callee_00314dfc(tmp2);
    r7u_callee_00360494(&r7u_data_00571700);
    return;
  }
  return;
}
