/* GT PSP EBOOT 0x002521e0 - leaf helper */
#include "r4u_st.h"

void fn_str_strecord_002521e0(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    r4u_callee_0028e114(r4u_arru32_004f2e10, r4u_str_004ab780, 0x20, r4u_code_002521a8, r4u_code_002542c4, r4u_code_002521cc);
    return;
  }
  return;
}
