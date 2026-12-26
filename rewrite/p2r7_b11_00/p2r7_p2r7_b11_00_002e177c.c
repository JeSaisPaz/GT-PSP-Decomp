/* GT PSP EBOOT 0x002e177c - leaf helper */
#include "p2r7_b11_00.h"
void p2r7_p2r7_b11_00_002e177c(u32 value, Arg1Object_620ee1 *value2, u32 value3, s32 value4)
{
  Frame_002e177c frame;
  u32 result;
  s32 state;
  (void) value;
  result = GT_LOAD_FN(Vcall_002e177c_1, value2->ptr_34)(value2);
  state = GT_LOAD_FN(Vcall_002e177c_1, value2->ptr_34)(value2);
  if (state == 0)
  {
    value4 = 0;
  }
  if ((((((s32) ((u32) value2->u16_58)) >> (value3 & 0x1f)) & 1U) & ((u32) (value4 == 0))) == 0)
  {
    if (((((s32) ((u32) value2->u16_56)) >> (value3 & 0x1f)) & 1U) != 0)
    {
      frame.slot_60 = 10;
      frame.slot_5c = value3;
      FUN_002e45e8((s32) value2->s16_1a, &frame.slot_60);
    }
    if (value4 == 0)
    {
      frame.slot_60 = 6;
      frame.slot_58 = 0;
    }
    else
    {
      frame.slot_60 = 5;
      frame.slot_58 = result;
      frame.slot_54 = state << 5;
    }
    frame.slot_5c = (value3 << 0x18) | result;
    FUN_002e45e8((s32) value2->s16_1a, &frame.slot_60);
  }
  return;
}
