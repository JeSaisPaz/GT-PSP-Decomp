/* GT PSP EBOOT 0x0025b730 - leaf helper */
#include "r4u_thread.h"

void r4u_thread_0025b730(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    r4u_callee_0028e114(r4u_arru32_004fb1a4, r4u_str_004ac100, 0x18, r4u_code_0025b388, r4u_code_0025ca84, r4u_code_0025b3ac);
    return;
  }
  return;
}
