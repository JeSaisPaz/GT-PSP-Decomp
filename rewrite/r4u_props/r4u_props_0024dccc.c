/* GT PSP EBOOT 0x0024dccc - leaf helper */
#include "r4u_props.h"

void r4u_props_0024dccc(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    r4u_callee_0028e114(r4u_arru32_004f2d64, r4u_str_004ab3c0, 0x38, r4u_code_0024dc9c, r4u_code_0024e0b0, r4u_code_0024dcc0);
    return;
  }
  return;
}
