/* GT PSP EBOOT 0x0024f56c - leaf helper */
#include "r4u_st.h"

u32 r4u_st_0024f56c(s32 value, u32 value2, void *value3)
{
  s32 state;
  (void) value2;
  state = r4u_callee_004191ac(value + 0x38, value3);
  return (u8) ((value + 0x3c) != state);
}
