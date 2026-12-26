/* GT PSP EBOOT 0x0024c288 - leaf helper */
#include "p2r9s_b09_00.h"
__attribute__((optimize("no-optimize-sibling-calls"))) s32 p2r9s_p2r9s_b09_00_0024c288(Arg0Object_31816b *value, Arg1Object_3677d2 *object2)
{
  Frame_0024c288 frame;
  u64 word;
  s32 state;
  u32 *aux_ptr;
  u64 result;
  if (object2->u16_4 == 0)
  {
    state = value->s32_10;
    if (state == 0)
    {
      return FUN_0024b73c(value->s32_8, object2);
    }
    return FUN_0024b73c(state, object2);
  }
  if (value->s32_c != 0)
  {
    return FUN_0024cf48(value->s32_c);
  }
  state = value->s32_8;
  result = FUN_0024b5c0(0x20);
  word = result;
  frame.slot_2c = (u16) (word >> 0x20);
  frame.slot_20 = (u32) word;
  frame.slot_1c = (u16) (result >> 0x20);
  frame.slot_30 = (u32) result;
  aux_ptr = &frame.slot_30;
  return FUN_0024b73c(state, aux_ptr);
}
