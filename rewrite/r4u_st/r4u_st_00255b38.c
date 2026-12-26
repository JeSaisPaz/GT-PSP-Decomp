/* GT PSP EBOOT 0x00255b38 - leaf helper */
#include "r4u_st.h"

void r4u_st_00255b38(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    r4u_callee_0028e114(r4u_arru32_004f2e84, r4u_str_004aba08, 0x38, r4u_code_00255b08, r4u_code_00255f14, r4u_code_00255b2c);
    return;
  }
  return;
}
