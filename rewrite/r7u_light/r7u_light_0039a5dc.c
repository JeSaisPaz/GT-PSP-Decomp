/* GT PSP EBOOT 0x0039a5dc - leaf helper */
#include "r7u_light.h"

void r7u_light_0039a5dc(void)
{
  R7uObj_0039a5dc_tmp *tmp;
  u32 tmp2;
  if ((r7u_data_005716b8 == '\0') && ((tmp = r7u_callee2_0036041c(&r7u_data_005716b8), tmp != 0)))
  {
    tmp = r7u_callee2_0039a47c();
    tmp2 = r7u_callee_00397ed0();
    GT_STORE_P(tmp->f_8 , r7u_str_0049c15c);
    tmp->f_2c = tmp2;
    tmp->f_30 = 0;
    tmp2 = r7u_callee_0039a47c();
    r7u_callee_00314dfc(tmp2);
    r7u_callee_00360494(&r7u_data_005716b8);
    return;
  }
  return;
}
