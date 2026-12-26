/* GT PSP EBOOT 0x0039a808 - leaf helper */
#include "r7u_light.h"

void r7u_light_0039a808(void)
{
  R7uObj_0039a808_tmp *tmp;
  u32 tmp2;
  if ((r7u_data_005716c0 == '\0') && ((tmp = r7u_callee2_0036041c(&r7u_data_005716c0), tmp != 0)))
  {
    tmp = r7u_callee2_0039a6a8();
    tmp2 = r7u_callee_00397ed0();
    GT_STORE_P(tmp->f_8 , &r7u_data_0049c164);
    tmp->f_2c = tmp2;
    tmp->f_30 = 0;
    tmp2 = r7u_callee_0039a6a8();
    r7u_callee_00314dfc(tmp2);
    r7u_callee_00360494(&r7u_data_005716c0);
    return;
  }
  return;
}
