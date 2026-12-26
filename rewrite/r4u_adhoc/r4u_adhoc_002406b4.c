/* GT PSP EBOOT 0x002406b4 - leaf helper */
#include "r4u_adhoc.h"

void r4u_adhoc_002406b4(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    r4u_callee_0028e114(r4u_arru32_004f289c, r4u_str_004a9dfc, 0x20, (u32) (__UINTPTR_TYPE__) r4u_func_002403ec, r4u_code_00241324, r4u_code_00240410);
    return;
  }
  return;
}
