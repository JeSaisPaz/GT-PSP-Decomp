/* GT PSP EBOOT 0x003d0654 - leaf helper */
#include "p2r9s_b15_00.h"
void p2r9s_p2r9s_b15_00_003d0654(Arg0Object_fff1e6 *value, u32 value2, Arg2Object_ffb46c *value3)
{
  Frame_003d0654 frame;
  s32 state;
  void *aux_ptr;
  void *temp_ptr;
  u32 word;
  void *call_ptr;
  u32 data_word;
  (void) value2;
  call_ptr = ((void *) value) + 0xc;
  if ((value->u16_26 & 1) != 0)
  {
    FUN_00105b00(call_ptr, value2);
    value3->s32_7334 = (s32) value->s8_25;
    word = value->u32_24;
    data_word = value->u32_4;
    state = FUN_001059a0(call_ptr);
    if (state != 0)
    {
      aux_ptr = (void *) FUN_00105a28(call_ptr);
      temp_ptr = (void *) FUN_00105a38(call_ptr);
      frame.slot_48 = (u8) ((word & 0x3ffff) >> 0x11);
      GT_STORE_P(frame.slot_50 , (void *) value3);
      frame.slot_4c = data_word;
      FUN_003cf088(frame.slot_30, aux_ptr, temp_ptr, &frame.slot_50);
    }
  }
  return;
}
