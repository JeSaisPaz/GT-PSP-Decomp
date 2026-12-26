/* GT PSP EBOOT 0x00398938 - leaf helper */
#include "r7u_light.h"

u32 *r7u_light_00398938(void)
{
  s32 tmp;
  if ((r7u_data_00571708 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00571708), tmp != 0)))
  {
    r7u_data_00571808 = 0;
    r7u_data_00571804 = 0;
    r7u_data_00571800 = 0;
    r7u_callee_00360494(&r7u_data_00571708);
  }
  return &r7u_data_00571800;
}
