/* GT PSP EBOOT 0x002dea6c - leaf helper */
#include "g2m_b11.h"
u32 gen_g2m_b11_002dea6c(Arg0Object_7ea1c1 *value)
{
  Frame_002dea6c frame;
  s32 state;
  value->u32_98 = 0xffffffff;
  state = fn_sgxseq_002def08(value);
  if ((-1) < state)
  {
    frame.slot_20 = value->u32_18;
    value->s32_98 = state;
    frame.slot_24 = value->u32_14;
    frame.slot_28 = (s32) value->s16_12;
    frame.slot_30 = 0;
    frame.slot_2c = 0;
    FUN_002dfbe8(state, &frame.slot_30);
  }
  return (u8) ((-1) < state);
}
