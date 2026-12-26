/* GT PSP EBOOT 0x0024e868 - leaf helper */
#include "r4u_props.h"

void r4u_props_0024e868(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    r4u_callee_0028e114(r4u_arru32_004f2d9c, r4u_str_004ab4b0, 0x38, r4u_code_0024e630, r4u_code_0024ed30, r4u_code_0024e654);
    return;
  }
  return;
}
