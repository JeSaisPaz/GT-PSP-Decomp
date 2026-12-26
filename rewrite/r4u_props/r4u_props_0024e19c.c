/* GT PSP EBOOT 0x0024e19c - leaf helper */
#include "r4u_props.h"

void r4u_props_0024e19c(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    r4u_callee_0028e114(r4u_arru32_004f2d80, r4u_str_004ab438, 0x38, r4u_code_0024e16c, r4u_code_0024e574, r4u_code_0024e190);
    return;
  }
  return;
}
