/* GT PSP EBOOT 0x00398ac8 - leaf helper */
#include "r7u_light.h"

u32 *r7u_light_00398ac8(void)
{
  s32 tmp;
  if ((r7u_data_00571758 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00571758), tmp != 0)))
  {
    r7u_data_00571868 = 0;
    r7u_data_00571864 = 0;
    r7u_data_00571860 = 0;
    r7u_callee_00360494(&r7u_data_00571758);
  }
  return &r7u_data_00571860;
}
