/* GT PSP EBOOT 0x003a0f74 - leaf helper */
#include "r7u_light.h"

u32 *r7u_light_003a0f74(void)
{
  s32 tmp;
  if ((r7u_data_00570ff0 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00570ff0), tmp != 0)))
  {
    GT_STORE_P(r7u_ptr_00571254 , &r7u_data_004bb5c0);
    GT_STORE_P(r7u_ptr_00571250 , &r7u_data_00571258);
    r7u_data_0057124c = 0;
    r7u_callee_00360494(&r7u_data_00570ff0);
  }
  return &r7u_data_0057124c;
}
