/* GT PSP EBOOT 0x003981f8 - leaf helper */
#include "r7u_light.h"

u32 *r7u_light_003981f8(void)
{
  s32 tmp;
  if ((r7u_data_005717c0 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_005717c0), tmp != 0)))
  {
    r7u_data_00571844 = 0;
    r7u_data_00571840 = 0;
    r7u_data_0057183c = 0;
    r7u_callee_00360494(&r7u_data_005717c0);
  }
  return &r7u_data_0057183c;
}
