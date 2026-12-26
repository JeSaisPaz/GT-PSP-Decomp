/* GT PSP EBOOT 0x000876c8 - leaf helper */
#include "g2m_b02.h"
u32 gen_g2m_b02_000876c8(Arg0Object_3bbd2b *value, u32 value2, Arg2Object_0f81e6 *value3)
{
  Frame_000876c8 frame;
  frame.slot_94 = (s32) value3->s16_6;
  frame.slot_a4 = (s32) value3->s8_1;
  frame.slot_a0 = (s32) value3->s8_2;
  frame.slot_9c = (s32) value3->s8_3;
  frame.slot_98 = (s32) value3->s16_4;
  frame.slot_b0[0] = 0x24;
  frame.slot_a8 = value2;
  return FUN_0008f6a4(GT_LOAD_P(void, value->voidptr_18), frame.slot_b0);
}
