/* GT PSP EBOOT 0x00256000 - leaf helper */
#include "r4u_st.h"

void r4u_st_00256000(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    r4u_callee_0028e114(r4u_arru32_004f2ea0, r4u_str_004aba80, 0x38, r4u_code_00255fd0, r4u_code_002563dc, r4u_code_00255ff4);
    return;
  }
  return;
}
