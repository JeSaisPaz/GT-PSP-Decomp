/* GT PSP EBOOT 0x003c2550 - leaf helper */
#include "r7u_scene.h"

void fn_str_environment_003c2550(void)
{
  R7uObj_003c2550_tmp *tmp;
  u32 tmp2;
  u32 tmp3;
  if ((r7u_data_00572288 == '\0') && ((tmp = r7u_callee2_0036041c(&r7u_data_00572288), tmp != 0)))
  {
    tmp2 = r7u_callee_0039a208();
    tmp = r7u_callee_003b9034();
    tmp3 = r7u_callee_003b942c();
    tmp->f_30 = tmp2;
    GT_STORE_P(tmp->f_8 , r7u_str_0049ced8);
    tmp->f_2c = tmp3;
    tmp2 = r7u_callee2_003b9034();
    r7u_callee_00314dfc(tmp2);
    r7u_callee_00360494(&r7u_data_00572288);
    return;
  }
  return;
}
