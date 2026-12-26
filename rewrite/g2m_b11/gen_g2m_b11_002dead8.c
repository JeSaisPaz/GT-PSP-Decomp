/* GT PSP EBOOT 0x002dead8 - leaf helper */
#include "g2m_b11.h"
u32 gen_g2m_b11_002dead8(Arg0Object_7cf53a *value)
{
  Frame_002dead8 frame;
  s32 state;
  value->u32_98 = 0xffffffff;
  state = fn_sgxseq_002def08(value);
  if ((-1) < state)
  {
    value->s32_98 = state;
    frame.slot_28 = value->u32_14;
    frame.slot_24 = value->u32_18;
    frame.slot_30 = 1;
    frame.slot_2c = 0;
    FUN_002dfbe8(state, &frame.slot_30);
  }
  return (u8) ((-1) < state);
}
