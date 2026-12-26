/* GT PSP EBOOT 0x0039a328 - leaf helper */
#include "r7u_light.h"

void fn_str_simpleparameterset_0039a328(void)
{
  R7uObj_0039a328_tmp *tmp;
  u32 tmp2;
  if ((r7u_data_00571690 == '\0') && ((tmp = r7u_callee2_0036041c(&r7u_data_00571690), tmp != 0)))
  {
    tmp = r7u_callee2_0039a208();
    tmp2 = r7u_callee_00397ed0();
    GT_STORE_P(tmp->f_8 , r7u_str_0049c134);
    tmp->f_2c = tmp2;
    tmp->f_30 = 0;
    tmp2 = r7u_callee_0039a208();
    r7u_callee_00314dfc(tmp2);
    r7u_callee_00360494(&r7u_data_00571690);
    return;
  }
  return;
}
