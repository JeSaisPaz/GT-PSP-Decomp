/* GT PSP EBOOT 0x0039dba8 - leaf helper */
#include "r7u_light.h"

void r7u_light_0039dba8(void)
{
  s32 tmp;
  if ((r7u_data_00571498 == '\0') && ((tmp = r7u_callee_0036041c(&r7u_data_00571498), tmp != 0)))
  {
    r7u_callee_0039db64(&r7u_ptr_00571c68, &r7u_data_0049c1e8, 4);
    GT_STORE_P(r7u_ptr_00571c68 , &r7u_ptr_004bc550);
    r7u_callee_0039a328();
    r7u_callee_00360494(&r7u_data_00571498);
    return;
  }
  return;
}
