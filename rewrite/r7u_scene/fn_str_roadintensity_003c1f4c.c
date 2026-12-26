/* GT PSP EBOOT 0x003c1f4c - leaf helper */
#include "r7u_scene.h"

void fn_str_roadintensity_003c1f4c(void)
{
  R7uObj_003c1f4c_tmp *tmp;
  u32 tmp2;
  if ((r7u_data_005722a8 == '\0') && ((tmp = r7u_callee2_0036041c(&r7u_data_005722a8), tmp != 0)))
  {
    tmp = r7u_callee2_003c1da8();
    tmp2 = r7u_callee_003b942c();
    GT_STORE_P(tmp->f_8 , r7u_str_0049ce70);
    tmp->f_2c = tmp2;
    tmp->f_30 = 0;
    tmp2 = r7u_callee_003c1da8();
    r7u_callee_00314dfc(tmp2);
    r7u_callee_00360494(&r7u_data_005722a8);
    return;
  }
  return;
}
