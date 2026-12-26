/* GT PSP EBOOT 0x003983ec - leaf helper */
#include "r7u_light.h"

u32 *r7u_light_003983ec(void)
{
  s32 tmp;
  if ((r7u_data_00571770 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00571770), tmp != 0)))
  {
    r7u_data_0057182c = 0;
    r7u_data_00571828 = 0;
    r7u_data_00571824 = 0;
    r7u_callee_00360494(&r7u_data_00571770);
  }
  return &r7u_data_00571824;
}
