/* GT PSP EBOOT 0x000f660c - leaf helper */
#include "p2r8_b03_00.h"
s64 p2r8_p2r8_b03_00_000f660c(Arg0Object_2111a3 *value, Arg1Object_5838d8 *object2, Arg2Object_e46b3d *object3, u32 value4, u32 value5)
{
  Frame_000f660c frame;
  s16 word;
  u32 result;
  LocalView_p2r8_b03_00_000f660c_fval *object_ptr;
  Arg2Object_e46b3d *item_ptr;
  float value_f;
  float scale_f;
  float ratio_f;
  u64 call_result;
  ratio_f = 0.5f;
  frame.slot_60 = FUN_2f08_003a8270(value4, object3);
  frame.slot_b8 = frame.slot_60;
  FUN_afa0_003a8428(&frame.slot_a4, (s32) frame.slot_60, (s32) (((u64) frame.slot_60) >> 0x20));
  frame.slot_94 = GenNegF(frame.slot_a4);
  frame.slot_90 = frame.slot_9c;
  frame.slot_98 = frame.slot_9c;
  frame.slot_c0 = value5;
  frame.slot_bc = value5;
  frame.slot_8c = frame.slot_94;
  FUN_000f6d1c(&frame.slot_50, GT_LOAD_P(void, value->voidptr_4), &frame.slot_c0);
  GT_STORE_P(frame.slot_b0 , GT_LOAD_P(LocalView_p2r8_b03_00_000f660c_fval, frame.slot_50));
  GT_STORE_P(frame.slot_ac , (void *) GT_LOAD_P(LocalView_p2r8_b03_00_NestedView_000f660c_1, frame.slot_4c));
  GT_STORE_P(frame.slot_a8 , GT_LOAD_P(s16, frame.slot_48));
  do
  {
    if ((((void *) GT_LOAD_P(s16, frame.slot_48)) <= ((void *) GT_LOAD_P(LocalView_p2r8_b03_00_NestedView_000f660c_1, frame.slot_4c))) || (GT_LOAD_P(LocalView_p2r8_b03_00_000f660c_fval, frame.slot_50) == 0))
    {
      return 0xffffffff;
    }
    word = GT_LOAD_P(LocalView_p2r8_b03_00_NestedView_000f660c_1, frame.slot_4c)->u32_0;
    GT_STORE_P(frame.slot_4c , (LocalView_p2r8_b03_00_NestedView_000f660c_1 *) (((u8 *) GT_LOAD_P(LocalView_p2r8_b03_00_NestedView_000f660c_1, frame.slot_4c)) + 4));
    object_ptr = (void *) ((word * 0x10) + GT_LOAD_P(u8, frame.slot_50));
    item_ptr = ((void *) object_ptr) + 0x10;
    if (object_ptr->s16_c < 0)
    {
      item_ptr = ((void *) item_ptr) + ((object_ptr->s16_c * 4) * 4);
    }
    frame.slot_84 = GenSubF(object_ptr->f32_8, object3->f32_8);
    frame.slot_7c = GenSubF(item_ptr->f32_8, object3->f32_8);
    frame.slot_88 = GenSubF(object_ptr->f32_0, object3->f32_0);
    frame.slot_80 = GenSubF(item_ptr->f32_0, object3->f32_0);
    call_result = FUN_003b7e54(&frame.slot_88, &frame.slot_98);
    frame.slot_60 = call_result;
    FUN_003b7f50(&frame.slot_78, (s32) call_result, (s32) (((u64) call_result) >> 0x20));
  }
  while ((((0.0f < GenAddF(frame.slot_78, frame.slot_74)) || (GenAddF(frame.slot_70, frame.slot_6c) < 0.0f)) || ((scale_f = GenSubF(GenMulF(frame.slot_88, frame.slot_7c), GenMulF(frame.slot_84, frame.slot_80)), 0.0f < scale_f))) || (GenAddF(scale_f, GenSubF(GenAddF(frame.slot_70, frame.slot_6c), GenAddF(frame.slot_78, frame.slot_74))) < 0.0f));
  frame.slot_a4 = GenSubF(item_ptr->f32_8, object_ptr->f32_8);
  frame.slot_9c = GenSubF(object_ptr->f32_0, item_ptr->f32_0);
  frame.slot_a0 = 0.0f;
  result = FUN_003b7e8c(&frame.slot_a4);
  FUN_003b7ef8(&frame.slot_a4, result);
  object2->f32_8 = frame.slot_9c;
  object2->f32_0 = frame.slot_a4;
  object2->f32_4 = frame.slot_a0;
  scale_f = object_ptr->f32_8;
  value_f = object_ptr->f32_0;
  object2->f32_18 = 0.0f;
  object2->f32_14 = ratio_f;
  object2->f32_10 = ratio_f;
  object2->f32_c = GenNegF(GenAddF(GenMulF(frame.slot_a4, value_f), GenMulF(frame.slot_9c, scale_f)));
  return value5;
}
