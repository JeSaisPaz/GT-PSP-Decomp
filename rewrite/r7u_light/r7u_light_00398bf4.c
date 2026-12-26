/* GT PSP EBOOT 0x00398bf4 - leaf helper */
#include "r7u_light.h"

u32 *r7u_light_00398bf4(void)
{
  s32 tmp;
  if ((r7u_data_00571760 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00571760), tmp != 0)))
  {
    r7u_data_0057185c = 0;
    r7u_data_00571858 = 0;
    r7u_data_00571854 = 0;
    r7u_callee_00360494(&r7u_data_00571760);
  }
  return &r7u_data_00571854;
}
