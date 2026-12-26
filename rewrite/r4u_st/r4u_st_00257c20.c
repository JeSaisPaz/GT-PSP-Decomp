/* GT PSP EBOOT 0x00257c20 - leaf helper */
#include "r4u_st.h"

s32 r4u_st_00257c20(u32 value, u32 value2)
{
  if (value2 < 0x10)
  {
    value2 = 4;
    if ((4 < value) && ((value2 = 8, 8 < value)))
    {
      value2 = 0x10;
    }
  }
  return r4u_callee_003274d8(value2, value);
}
