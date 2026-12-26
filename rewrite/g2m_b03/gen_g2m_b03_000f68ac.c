/* GT PSP EBOOT 0x000f68ac - leaf helper */
#include "g2m_b03.h"
s64 gen_g2m_b03_000f68ac(Arg0Object_2111a3 *value, Arg1Object_5838d8 *object2, Arg3Object_e46b3d *object3, Arg3Object_e46b3d *object4, u32 value5)
{
  Frame_000f68ac frame;
  s16 word;
  u32 result;
  LocalView_g2m_b03_000f68ac_fval *object_ptr;
  Arg3Object_e46b3d *item_ptr;
  float value_f;
  float scale_f;
  float ratio_f;
  u64 call_result;
  frame.slot_90 = object4->f32_8;
  frame.slot_8c = GenNegF(object4->f32_0);
  ratio_f = 0.5f;
  frame.slot_b0 = value5;
  frame.slot_ac = value5;
  frame.slot_88 = frame.slot_90;
  frame.slot_84 = frame.slot_8c;
  FUN_000f6d1c(&frame.slot_60, GT_LOAD_P(void, value->voidptr_4), &frame.slot_b0);
  GT_STORE_P(frame.slot_a8 , (void *) GT_LOAD_P(LocalView_g2m_b03_000f68ac_fval, frame.slot_60));
  GT_STORE_P(frame.slot_a4 , (void *) GT_LOAD_P(LocalView_g2m_b03_NestedView_000f68ac_1, frame.slot_5c));
  GT_STORE_P(frame.slot_a0 , (void *) GT_LOAD_P(s16, frame.slot_58));
  do
  {
    if ((((void *) GT_LOAD_P(s16, frame.slot_58)) <= ((void *) GT_LOAD_P(LocalView_g2m_b03_NestedView_000f68ac_1, frame.slot_5c))) || (GT_LOAD_P(LocalView_g2m_b03_000f68ac_fval, frame.slot_60) == 0))
    {
      return 0xffffffff;
    }
    word = GT_LOAD_P(LocalView_g2m_b03_NestedView_000f68ac_1, frame.slot_5c)->u32_0;
    GT_STORE_P(frame.slot_5c , (LocalView_g2m_b03_NestedView_000f68ac_1 *) (((u8 *) GT_LOAD_P(LocalView_g2m_b03_NestedView_000f68ac_1, frame.slot_5c)) + 4));
    object_ptr = (void *) ((word * 0x10) + GT_LOAD_P(u8, frame.slot_60));
    item_ptr = ((void *) object_ptr) + 0x10;
    if (object_ptr->s16_c < 0)
    {
      item_ptr = ((void *) item_ptr) + ((object_ptr->s16_c * 4) * 4);
    }
    frame.slot_7c = GenSubF(object_ptr->f32_8, object3->f32_8);
    frame.slot_74 = GenSubF(item_ptr->f32_8, object3->f32_8);
    frame.slot_80 = GenSubF(object_ptr->f32_0, object3->f32_0);
    frame.slot_78 = GenSubF(item_ptr->f32_0, object3->f32_0);
    call_result = FUN_003b7e54(&frame.slot_80, &frame.slot_90);
    frame.slot_50 = call_result;
    FUN_003b7f50(&frame.slot_70, (s32) call_result, (s32) (((u64) call_result) >> 0x20));
  }
  while (((0.0f < GenAddF(frame.slot_70, frame.slot_6c)) || (GenAddF(frame.slot_68, frame.slot_64) < 0.0f)) || (0.0f < GenSubF(GenMulF(frame.slot_80, frame.slot_74), GenMulF(frame.slot_7c, frame.slot_78))));
  frame.slot_9c = GenSubF(item_ptr->f32_8, object_ptr->f32_8);
  frame.slot_94 = GenSubF(object_ptr->f32_0, item_ptr->f32_0);
  frame.slot_98 = 0.0f;
  result = FUN_003b7e8c(&frame.slot_9c);
  FUN_003b7ef8(&frame.slot_9c, result);
  object2->f32_8 = frame.slot_94;
  object2->f32_0 = frame.slot_9c;
  object2->f32_4 = frame.slot_98;
  value_f = object_ptr->f32_8;
  scale_f = object_ptr->f32_0;
  object2->f32_18 = 0.0f;
  object2->f32_14 = ratio_f;
  object2->f32_10 = ratio_f;
  object2->f32_c = GenNegF(GenAddF(GenMulF(frame.slot_9c, scale_f), GenMulF(frame.slot_94, value_f)));
  return value5;
}
