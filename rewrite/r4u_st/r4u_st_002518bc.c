/* GT PSP EBOOT 0x002518bc - leaf helper */
#include "r4u_st.h"

void r4u_st_002518bc(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    r4u_callee_0028e114(r4u_arru32_004f2df0, r4u_str_004ab6d8, 0x38, r4u_code_0025188c, r4u_code_00251c98, r4u_code_002518b0);
    return;
  }
  return;
}
