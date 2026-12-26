/* GT PSP EBOOT 0x0025d9fc - leaf helper */
#include "r4u_thread.h"

void r4u_thread_0025d9fc(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    r4u_callee_0028e114(r4u_arru32_004fb1e0, r4u_str_004ac214, 0x5c, r4u_code_0025d5e4, r4u_code_0025e170, r4u_code_0025d608);
    r4u_callee_003168e4(r4u_arru32_004fb1fc, r4u_code_0025d614, 0);
    return;
  }
  return;
}
