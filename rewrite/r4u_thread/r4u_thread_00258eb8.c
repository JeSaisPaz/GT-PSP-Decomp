/* GT PSP EBOOT 0x00258eb8 - leaf helper */
#include "r4u_thread.h"

void r4u_thread_00258eb8(u32 value, u32 value2, u32 value3, u32 value4, u32 value5)
{
  R4uFrame_00258eb8 frame;
  s32 state;
  state = r4u_callee_00257bd4();
  if (state != 0)
  {
    r4u_callee_00258d48(frame.f_2c, value, value2, value3, value4, value5);
    r4u_callee_003057a4(GT_LOAD_P(u8, frame.f_2c[0]), 1);
    if (((GT_LOAD_P(u8, frame.f_2c[0]) + (-0xc)) != r4u_arru8_00570fd0) && ((state = r4u_callee_0035c804(GT_LOAD_P(u8, frame.f_2c[0]) + (-4), 0xffffffff), state < 1)))
    {
      r4u_callee_0038142c(GT_LOAD_P(u8, frame.f_2c[0]) + (-0xc), frame.f_30);
    }
  }
  return;
}
