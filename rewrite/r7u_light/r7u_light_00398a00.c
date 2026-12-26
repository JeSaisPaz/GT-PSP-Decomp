/* GT PSP EBOOT 0x00398a00 - leaf helper */
#include "r7u_light.h"

u32 *r7u_light_00398a00(void)
{
  s32 tmp;
  if ((r7u_data_00571788 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00571788), tmp != 0)))
  {
    r7u_data_00571850 = 0;
    r7u_data_0057184c = 0;
    r7u_data_00571848 = 0;
    r7u_callee_00360494(&r7u_data_00571788);
  }
  return &r7u_data_00571848;
}
