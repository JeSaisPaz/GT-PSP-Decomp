/* GT PSP EBOOT 0x002493e0 - leaf helper */
#include "r4u_io.h"

void fn_str_libfont_prx_002493e0(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    r4u_callee_0032add4(r4u_arru32_004f28f0, r4u_str_004ab140);
    return;
  }
  return;
}
