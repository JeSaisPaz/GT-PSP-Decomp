/* GT PSP EBOOT 0x002549d0 - leaf helper */
#include "r4u_st.h"

void *r4u_st_002549d0(void *value, u32 value2, u32 value3)
{
  R4uFrame_002549d0 frame;
  (void) value2;
  frame.f_20[0] = value3;
  r4u_callee2_00257ab8(value, frame.f_20);
  return value;
}
