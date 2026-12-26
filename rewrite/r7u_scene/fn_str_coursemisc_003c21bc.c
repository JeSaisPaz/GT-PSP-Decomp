/* GT PSP EBOOT 0x003c21bc - leaf helper */
#include "r7u_scene.h"

void fn_str_coursemisc_003c21bc(void)
{
  R7uObj_003c21bc_tmp *tmp;
  u32 tmp2;
  if ((r7u_data_00572298 == '\0') && ((tmp = r7u_callee2_0036041c(&r7u_data_00572298), tmp != 0)))
  {
    tmp = r7u_callee2_003c2018();
    tmp2 = r7u_callee_003b942c();
    GT_STORE_P(tmp->f_8 , r7u_str_0049ce80);
    tmp->f_2c = tmp2;
    tmp->f_30 = 0;
    tmp2 = r7u_callee_003c2018();
    r7u_callee_00314dfc(tmp2);
    r7u_callee_00360494(&r7u_data_00572298);
    return;
  }
  return;
}
