/* GT PSP EBOOT 0x002f97b0 - leaf helper */
#include "p2r9g_b11_00.h"
void p2r9g_p2r9g_b11_00_002f97b0(float fvalue, float fvalue2, Arg2Object_d108ec *value3)
{
  u64 pair_40;
  Frame_002f97b0 frame;
  LocalView_p2r9g_b11_00_002f97b0_fval *object_ptr;
  float value_f;
  float scale_f;
  frame.slot_90 = FUN_003a8230(gt_u32_from_ptr(value3));
  pair_40 = FUN_00442020(&frame.slot_90, ((void *) value3) + 0x38);
  GT_STORE_P(frame.slot_40 , (LocalView_p2r9g_b11_00_002f97b0_fval *) gt_ptr_from_u32((u32) pair_40));
  object_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b11_00_002f97b0_fval, frame.slot_40)->voidptr_0);
  frame.slot_5c = GenNegF(object_ptr->f32_0);
  frame.slot_58 = GenNegF(object_ptr->f32_4);
  frame.slot_54 = GenNegF(object_ptr->f32_8);
  frame.slot_50 = object_ptr->f32_c;
  frame.slot_7c = pair_40;
  FUN_5ac6_003a8284(&frame.slot_74, &frame.slot_5c, (s32) (pair_40 >> 0x20));
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002f97b0_fval, value3->ptr_d8);
  scale_f = GenAddF(GenAddF(GenAbsF(GenMulF(GenMulF(GenSubF(object_ptr->f32_10, object_ptr->f32_0), GenSubF(object_ptr->f32_14, object_ptr->f32_4)), frame.slot_6c)), GenAbsF(GenMulF(GenMulF(GenSubF(object_ptr->f32_14, object_ptr->f32_4), GenSubF(object_ptr->f32_18, object_ptr->f32_8)), frame.slot_74))), GenAbsF(GenMulF(GenMulF(GenSubF(object_ptr->f32_10, object_ptr->f32_0), GenSubF(object_ptr->f32_18, object_ptr->f32_8)), frame.slot_70)));
  value_f = (float) thunk_FUN_003b7e94(&frame.slot_74, &frame.slot_74);
  if (value_f != 0.0f)
  {
    frame.slot_8c = FUN_00441e40(GenMulF(value_f, GenMulF(scale_f, GenMulF(GenMulF(GenNegF(fvalue), fvalue2), 0.5f))), ((void *) value3) + 0x38);
    pair_40 = frame.slot_8c;
    GT_STORE_P(frame.slot_40 , (LocalView_p2r9g_b11_00_002f97b0_fval *) gt_ptr_from_u32((u32) pair_40));
    frame.slot_84 = FUN_00441e00(GenDivF(1.0f, GenSqrtF(value_f)), &frame.slot_8c);
    pair_40 = frame.slot_84;
    GT_STORE_P(frame.slot_40 , (LocalView_p2r9g_b11_00_002f97b0_fval *) gt_ptr_from_u32((u32) pair_40));
    FUN_00442718(&frame.slot_5c, (s32) frame.slot_84, *((u32 *) ((__INTPTR_TYPE__) (((s32) frame.slot_84) + 4))));
    FUN_003b7ecc(frame.slot_68, &frame.slot_5c, ((u8 *) (&frame.slot_84)) + 4);
    FUN_00442508(((void *) value3) + 0x80, frame.slot_68);
  }
  return;
}
