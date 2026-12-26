/* GT PSP EBOOT 0x00255674 - leaf helper */
#include "r4u_st.h"

void r4u_st_00255674(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    r4u_callee_0028e114(r4u_arru32_004f2e68, r4u_str_004ab990, 0x38, r4u_code_00255644, r4u_code_00255a4c, r4u_code_00255668);
    return;
  }
  return;
}
