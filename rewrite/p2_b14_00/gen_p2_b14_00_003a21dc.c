/* GT PSP EBOOT 0x003a21dc - leaf helper */
#include "p2_b14_00.h"
void gen_p2_b14_00_003a21dc(Arg0Object_4a877a *value, Arg1Object_c76783 *object2)
{
  Frame_003a21dc frame;
  LocalView_p2_b14_00_003a21dc_tmp *object_ptr;
  void *aux_ptr;
  if (GT_LOAD_P(LocalView_p2_b14_00_NestedView_003a21dc_1, value->ptr_8)->s16_7a < 1)
  {
    aux_ptr = GT_LOAD_P(void, value->voidptr_c);
    object_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2_b14_00_003a21dc_tmp, value->ptr_10)->voidptr_30);
    frame.slot_18 = object_ptr->u32_c;
    frame.slot_20 = object_ptr->u32_4;
    frame.slot_1c = object_ptr->u32_8;
    frame.slot_14 = 0x3f800000;
  }
  else
  {
    frame.slot_14 = 0x3f800000;
    frame.slot_20 = 0;
    frame.slot_1c = 0;
    frame.slot_18 = 0;
    FUN_000814dc(GT_LOAD_P(LocalView_p2_b14_00_NestedView_003a21dc_1, value->ptr_8), &frame.slot_20, 0);
    aux_ptr = GT_LOAD_P(LocalView_p2_b14_00_NestedView_003a21dc_1, value->ptr_8);
  }
  FUN_b23f_00346774(&frame.slot_20, aux_ptr, &frame.slot_20);
  object2->f32_4 = GenBitsF32((u32) frame.slot_1c);
  object2->f32_0 = GenBitsF32((u32) frame.slot_20);
  object2->f32_8 = GenBitsF32((u32) frame.slot_18);
  return;
}
