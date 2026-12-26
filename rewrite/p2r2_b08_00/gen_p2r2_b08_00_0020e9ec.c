/* GT PSP EBOOT 0x0020e9ec - leaf helper */
#include "p2r2_b08_00.h"
u32 gen_p2r2_b08_00_0020e9ec(Arg0Object_acbcb5 *value, Arg1Object_1180e7 *object2)
{
  Frame_0020e9ec frame;
  u64 word;
  s64 data_word;
  s64 field_value;
  u32 state;
  u32 status;
  u32 raw_word;
  frame.slot_30 = object2->u32_0;
  frame.slot_2c = object2->u32_4;
  frame.slot_24 = object2->u32_c;
  frame.slot_20 = object2->u32_10;
  frame.slot_28 = object2->u32_8;
  FUN_0020e8fc(&frame.slot_30);
  raw_word = 0;
  if ((frame.slot_2c <= value->u32_4) && ((raw_word = 1, value->u32_4 <= frame.slot_2c)))
  {
    word = ((u64) value->u32_8) * ((u64) value->u32_c);
    data_word = (word & 0xffffffff) * ((u64) frame.slot_20);
    state = ((s32) (((u64) data_word) >> 0x20)) + (frame.slot_20 * ((s32) (word >> 0x20)));
    field_value = ((((u64) frame.slot_28) * ((u64) frame.slot_24)) & 0xffffffff) * ((u64) value->u32_10);
    status = ((s32) (((u64) field_value) >> 0x20)) + (value->u32_10 * ((s32) ((((u64) frame.slot_28) * ((u64) frame.slot_24)) >> 0x20)));
    raw_word = 0;
    if ((status <= state) && ((state != status) || (((u32) field_value) <= ((u32) data_word))))
    {
      raw_word = 1;
    }
  }
  return raw_word;
}
