/* GT PSP EBOOT 0x00254974 - leaf helper */
#include "r4u_st.h"

void fn_str_stobject_00254974(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    r4u_callee_0028e114(r4u_arru32_004f2e2c, r4u_str_004ab86c, 0x3c, r4u_code_002548e0, r4u_code_00254de0, r4u_code_00254904);
    return;
  }
  return;
}
