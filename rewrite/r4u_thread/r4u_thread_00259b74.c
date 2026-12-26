/* GT PSP EBOOT 0x00259b74 - leaf helper */
#include "r4u_thread.h"

void r4u_thread_00259b74(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    r4u_callee_0028e114(r4u_arru32_004fb188, r4u_str_004ac088, 0x20, r4u_code_00259720, r4u_code_0025b244, r4u_code_00259744);
    return;
  }
  return;
}
