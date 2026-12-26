/* GT PSP EBOOT 0x002567d4 - leaf helper */
#include "r4u_st.h"

void *r4u_st_002567d4(void *value, u32 value2, u32 value3)
{
  R4uFrame_002567d4 frame;
  (void) value2;
  frame.f_20 = value3;
  r4u_callee_00257ab8(frame.f_1c, &frame.f_20);
  r4u_callee_00257a78(value, frame.f_1c);
  r4u_callee_002579ec(frame.f_1c);
  return value;
}
