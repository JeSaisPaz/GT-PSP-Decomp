/* GT PSP EBOOT 0x003b59c4 - leaf helper */
#include "r7u_world.h"

void fn_str_smokelightsetting_003b59c4(void)
{
  R7uObj_003b59c4_tmp *tmp;
  u32 tmp2;
  if ((r7u_data_00572038 == '\0') && ((tmp = r7u_callee2_0036041c(&r7u_data_00572038), tmp != 0)))
  {
    tmp = r7u_callee2_003b5860();
    tmp2 = r7u_callee_003b5194();
    GT_STORE_P(tmp->f_8 , r7u_str_0049cba4);
    tmp->f_2c = tmp2;
    tmp->f_30 = 0;
    tmp2 = r7u_callee_003b5860();
    r7u_callee_00314dfc(tmp2);
    r7u_callee_00360494(&r7u_data_00572038);
    return;
  }
  return;
}
