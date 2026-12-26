/* GT PSP EBOOT 0x00259060 - leaf helper */
#include "r4u_thread.h"

void fn_str_hvariable_00259060(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    r4u_callee_0028e114(r4u_arru32_004fb168, r4u_str_004ac008, 0x18, r4u_code_00258f88, r4u_code_00259184, r4u_code_00258fac);
    return;
  }
  return;
}
