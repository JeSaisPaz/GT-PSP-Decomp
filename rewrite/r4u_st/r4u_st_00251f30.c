/* GT PSP EBOOT 0x00251f30 - leaf helper */
#include "r4u_st.h"

void r4u_st_00251f30(void *value, u32 value2)
{
  R4uFrame_00251f30 frame;
  u32 result;
  result = r4u_callee3_00257c20(0x14, 4);
  r4u_callee_00251d70(result, value2);
  frame.f_20[0] = result;
  r4u_callee2_00257ab8(value, frame.f_20);
  return;
}
