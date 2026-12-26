/* GT PSP EBOOT 0x002ce174 - leaf helper */
#include "p2_b11_00.h"
void gen_p2_b11_00_002ce174(Arg0Object_789828 *value, u32 value2)
{
  Frame_002ce174 frame;
  LocalView_p2_b11_00_002ce174_tmp *object_ptr;
  u32 word;
  u32 data_word;
  FUN_002cd518(GT_LOAD_P(LocalView_p2_b11_00_002ce174_tmp, value->ptr_78), &frame.slot_20, value2);
  value->f32_20 = GenBitsF32((u32) frame.slot_20);
  value->f32_28 = GenBitsF32((u32) frame.slot_18);
  value->f32_24 = GenBitsF32((u32) frame.slot_1c);
  object_ptr = (LocalView_p2_b11_00_002ce174_tmp *) ((((u8 *) GT_LOAD_P(LocalView_p2_b11_00_002ce174_tmp, value->ptr_78)) + ((GT_LOAD_P(LocalView_p2_b11_00_002ce174_tmp, value->ptr_78)->s32_1c0 * 0x50))) + 128);
  word = object_ptr->u32_44;
  data_word = object_ptr->u32_48;
  value->f32_2c = GenBitsF32((u32) object_ptr->u32_40);
  value->f32_34 = GenBitsF32((u32) data_word);
  value->f32_30 = GenBitsF32((u32) word);
  return;
}
