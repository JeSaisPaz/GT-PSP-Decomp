/* GT PSP EBOOT 0x00251184 - leaf helper */
#include "r4u_st.h"

void fn_str_ststring_00251184(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    r4u_callee_0028e114(r4u_arru32_004f2dd4, r4u_str_004ab614, 0x3c, r4u_code_00251154, r4u_code_0025186c, r4u_code_00251178);
    return;
  }
  return;
}
