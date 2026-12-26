/* GT PSP EBOOT 0x002551a4 - leaf helper */
#include "r4u_st.h"

void r4u_st_002551a4(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    r4u_callee_0028e114(r4u_arru32_004f2e4c, r4u_str_004ab918, 0x38, r4u_code_00255174, r4u_code_00255588, r4u_code_00255198);
    return;
  }
  return;
}
