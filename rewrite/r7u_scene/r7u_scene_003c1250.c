/* GT PSP EBOOT 0x003c1250 - leaf helper */
#include "r7u_scene.h"

void r7u_scene_003c1250(void)
{
  R7uObj_003c1250_tmp *tmp;
  u32 tmp2;
  if ((r7u_data_00572290 == '\0') && ((tmp = r7u_callee2_0036041c(&r7u_data_00572290), tmp != 0)))
  {
    tmp = r7u_callee2_003c10ac();
    tmp2 = r7u_callee_003b942c();
    GT_STORE_P(tmp->f_8 , r7u_str_0049cdf4);
    tmp->f_2c = tmp2;
    tmp->f_30 = 0;
    tmp2 = r7u_callee_003c10ac();
    r7u_callee_00314dfc(tmp2);
    r7u_callee_00360494(&r7u_data_00572290);
    return;
  }
  return;
}
