/* GT PSP EBOOT 0x002564e8 - leaf helper */
#include "r4u_st.h"

void r4u_st_002564e8(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    r4u_callee_0028e114(r4u_arru32_004f2ebc, r4u_str_004abaf0, 0x44, r4u_code_00256498, r4u_code_00256b58, r4u_code_002564bc);
    return;
  }
  return;
}
