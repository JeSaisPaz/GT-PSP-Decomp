/* GT PSP EBOOT 0x003b57b0 - leaf helper */
#include "r7u_world.h"

void fn_str_smokesetting_003b57b0(void)
{
  R7uObj_003b57b0_tmp *tmp;
  u32 tmp2;
  if ((r7u_data_00572040 == '\0') && ((tmp = r7u_callee2_0036041c(&r7u_data_00572040), tmp != 0)))
  {
    tmp = r7u_callee2_003b564c();
    tmp2 = r7u_callee_003b5194();
    GT_STORE_P(tmp->f_8 , r7u_str_0049cb94);
    tmp->f_2c = tmp2;
    tmp->f_30 = 0;
    tmp2 = r7u_callee_003b564c();
    r7u_callee_00314dfc(tmp2);
    r7u_callee_00360494(&r7u_data_00572040);
    return;
  }
  return;
}
