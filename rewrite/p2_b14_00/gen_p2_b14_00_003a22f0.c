/* GT PSP EBOOT 0x003a22f0 - leaf helper */
#include "p2_b14_00.h"
void gen_p2_b14_00_003a22f0(Arg0Object_e0f015 *value, Arg1Object_c76783 *object2)
{
  Frame_003a22f0 frame;
  LocalView_p2_b14_00_003a22f0_tmp *object_ptr;
  object_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2_b14_00_003a22f0_tmp, value->ptr_10)->voidptr_30) + (value->s32_1c * 0x30);
  frame.slot_1c = object_ptr->u32_8;
  frame.slot_20 = object_ptr->u32_4;
  frame.slot_18 = object_ptr->u32_c;
  frame.slot_14 = 0x3f800000;
  FUN_00346774(&frame.slot_20, value->u32_c, &frame.slot_20);
  object2->f32_4 = GenBitsF32((u32) frame.slot_1c);
  object2->f32_0 = GenBitsF32((u32) frame.slot_20);
  object2->f32_8 = GenBitsF32((u32) frame.slot_18);
  return;
}
