/* GT PSP EBOOT 0x002f371c - leaf helper */
#include "p2_b11_00.h"
void gen_p2_b11_00_002f371c(Arg0Object_59e34e *value, s32 value2)
{
  u8 *value_bytes = (u8 *) value;
  Frame_002f371c frame;
  frame.slot_18 = value->s32_8;
  frame.slot_14 = value->s32_20;
  GT_STORE_P(frame.slot_20 , (void *) (value_bytes - frame.slot_18));
  frame.slot_1c = value2 - frame.slot_14;
  if (value2 == 0)
  {
    frame.slot_14 = 0;
    frame.slot_1c = 0;
  }
  value->s32_20 = value2;
  GT_STORE_P(value->ptr_8 , (void *) value);
  FUN_0043beb8(&frame.slot_20, ((void *) value) + 0xc);
  FUN_0043c3cc(&frame.slot_20, ((void *) value) + 0x18, value->u16_14);
  FUN_0043c554(&frame.slot_20, ((void *) value) + 0x1c, value->u16_16);
  FUN_0043c81c(&frame.slot_20, ((void *) value) + 0x28, value->u16_24);
  FUN_0043c4c4(&frame.slot_20, ((void *) value) + 0x2c, value->u16_26);
  FUN_0043c1c4(&frame.slot_20, (Arg0Object_59e34e *) (value_bytes + 0x30));
  FUN_0043c724(&frame.slot_20, (Arg0Object_59e34e *) (value_bytes + 0x38), value->u16_34);
  return;
}
