/* GT PSP EBOOT 0x00399648 - leaf helper */
#include "r7u_light.h"

void fn_str_worldlight_00399648(void)
{
  R7uObj_00399648_tmp *tmp;
  u32 tmp2;
  if ((r7u_data_00571698 == '\0') && ((tmp = r7u_callee2_0036041c(&r7u_data_00571698), tmp != 0)))
  {
    tmp = r7u_callee2_003994e8();
    tmp2 = r7u_callee_00397ed0();
    GT_STORE_P(tmp->f_8 , r7u_str_0049c118);
    tmp->f_2c = tmp2;
    tmp->f_30 = 0;
    tmp2 = r7u_callee_003994e8();
    r7u_callee_00314dfc(tmp2);
    r7u_callee_00360494(&r7u_data_00571698);
    return;
  }
  return;
}
