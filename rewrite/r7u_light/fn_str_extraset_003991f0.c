/* GT PSP EBOOT 0x003991f0 - leaf helper */
#include "r7u_light.h"

void fn_str_extraset_003991f0(void)
{
  R7uObj_003991f0_tmp *tmp;
  u32 tmp2;
  if ((r7u_data_00571688 == '\0') && ((tmp = r7u_callee2_0036041c(&r7u_data_00571688), tmp != 0)))
  {
    tmp = r7u_callee2_00399090();
    tmp2 = r7u_callee_00397de0();
    GT_STORE_P(tmp->f_8 , r7u_str_0049c104);
    tmp->f_2c = tmp2;
    tmp->f_30 = 0;
    tmp2 = r7u_callee_00399090();
    r7u_callee_00314dfc(tmp2);
    r7u_callee_00360494(&r7u_data_00571688);
    return;
  }
  return;
}
