/* GT PSP EBOOT 0x0024b784 - leaf helper */
#include "p2r9s_b09_00.h"
void p2r9s_p2r9s_b09_00_0024b784(Arg0Object_140956 *value, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, u32 value7, u32 value8)
{
  Frame_0024b784 frame;
  u32 word;
  LocalView_p2r9s_b09_00_0024b784_ptr *object_ptr;
  u64 result;
  (void) value4;
  (void) value5;
  (void) value6;
  (void) value7;
  (void) value8;
  result = FUN_0024b5c0(value3);
  frame.slot_30 = result;
  sceFontGetCharInfo_00476cb0(value2, value3 & 0xffff, frame.slot_70);
  word = ((u32) result) >> 0x10;
  frame.slot_74 = value->s32_8 + (word * value->u16_12);
  frame.slot_7a = (u16) value->u8_5;
  frame.slot_78 = (u16) (value->u8_4 >> 1);
  frame.slot_7c = (u16) value->u8_4;
  frame.slot_88 = 0;
  frame.slot_76 = 0;
  frame.slot_84 = 0;
  frame.slot_80 = 0;
  FUN_00332018(frame.slot_74, 0, value->u16_12);
  sceFontGetCharGlyphImage_Clip_00476ca8(value2, value3 & 0xffff, &frame.slot_88, 0, 0, value->u8_4, value->u8_5);
  object_ptr = (void *) (((u8 *) GT_LOAD_P(LocalView_p2r9s_b09_00_0024b784_ptr, value->ptr_c)) + (word * 8));
  object_ptr->u8_0 = frame.slot_68;
  object_ptr->u8_1 = frame.slot_64;
  object_ptr->u8_2 = frame.slot_70[0];
  object_ptr->u8_3 = frame.slot_6c;
  object_ptr->s16_6 = (s16) value3;
  object_ptr->u16_4 = frame.slot_40;
  return;
}
