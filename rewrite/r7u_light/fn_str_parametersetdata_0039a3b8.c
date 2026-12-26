/* GT PSP EBOOT 0x0039a3b8 - leaf helper */
#include "r7u_light.h"

void fn_str_parametersetdata_0039a3b8(void)
{
  R7uObj_0039a3b8_tmp *tmp;
  u32 tmp2;
  u32 tmp3;
  if ((r7u_data_00571680 == '\0') && ((tmp = r7u_callee2_0036041c(&r7u_data_00571680), tmp != 0)))
  {
    tmp2 = r7u_callee_0039a208();
    tmp = r7u_callee_00397cb8();
    tmp3 = r7u_callee_00397de0();
    tmp->f_30 = tmp2;
    GT_STORE_P(tmp->f_8 , r7u_str_0049c148);
    tmp->f_2c = tmp3;
    tmp2 = r7u_callee2_00397cb8();
    r7u_callee_00314dfc(tmp2);
    r7u_callee_00360494(&r7u_data_00571680);
    return;
  }
  return;
}
