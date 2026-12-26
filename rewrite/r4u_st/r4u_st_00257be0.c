/* GT PSP EBOOT 0x00257be0 - leaf helper */
#include "r4u_st.h"

u32 r4u_st_00257be0(void)
{
  s32 state;
  s32 state2;
  state2 = *((s32 *) (GT_LOAD_P(void, r4u_ptr_004fbaac) + 0x10));
  state = r4u_callee_0032a6dc();
  return (u8) (state2 == state);
}
