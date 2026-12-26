/* GT PSP EBOOT 0x002fbecc - leaf helper */
#include "p2r9g_b11_01.h"
void p2r9g_p2r9g_b11_01_002fbecc(Arg0Object_e20b6e *object)
{
  u64 pair_a0;
  u64 pair_b0;
  Frame_002fbecc frame;
  LocalView_p2r9g_b11_01_002fbecc_ptr *object_ptr;
  LocalView_p2r9g_b11_01_002fbecc_fval *item_ptr;
  LocalView_p2r9g_b11_01_002fbecc_tmp *node_ptr;
  u32 result;
  LocalView_p2r9g_b11_01_002fbecc_fval *record_ptr;
  s32 offset;
  s32 delta;
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  float weight_f;
  float delta_f;
  float time_f;
  LocalView_p2r9g_b11_01_002fbecc_fval10 *owner_ptr;
  float rate_f;
  if ((object->u16_e2 & 1) != 0)
  {
    owner_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_01_002fbecc_fval10, object->ptr_b4);
    if (1.0f <= gt_fpu_from_bits((u32) (__UINTPTR_TYPE__) owner_ptr))
    {
      frame.slot_44 = 1.0f;
      frame.slot_48 = 0;
      frame.slot_4c = 0;
      frame.slot_50 = 0;
    }
    else
    {
      frame.slot_94 = 0x3f800000;
      frame.slot_98 = 0;
      rate_f = GenSqrtF(GenMulF(GenAddF(gt_fpu_from_bits((u32) (__UINTPTR_TYPE__) owner_ptr), 1.0f), 0.5f));
      frame.slot_90 = 0;
      GT_STORE_P(frame.slot_cc , (void *) (&object->f32_b0));
      frame.slot_a8 = FUN_003d8c84(&frame.slot_98, &frame.slot_cc);
      frame.slot_40 = frame.slot_a8;
      frame.slot_c8 = FUN_003d8c98(&frame.slot_a8);
      pair_a0 = FUN_003d8ca0(GenSqrtF(GenMulF(GenSubF(1.0f, gt_fpu_from_bits((u32) (__UINTPTR_TYPE__) owner_ptr)), 0.5f)), &frame.slot_c8);
      GT_STORE_P(frame.slot_a0 , (LocalView_p2r9g_b11_01_002fbecc_ptr *) gt_ptr_from_u32((u32) pair_a0));
      object_ptr = (void *) (GT_LOAD_P(u32, *((GT_PTR32(u32) *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b11_01_NestedView_002fbecc_2, GT_LOAD_P(LocalView_p2r9g_b11_01_002fbecc_ptr, frame.slot_a0)->ptr_0))[1]))));
      frame.slot_68 = object_ptr->u32_0;
      frame.slot_64 = object_ptr->u32_4;
      frame.slot_60 = object_ptr->u32_8;
      frame.slot_40 = pair_a0;
      FUN_003aa2b0(&frame.slot_5c, GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b11_01_NestedView_002fbecc_2, GT_LOAD_P(LocalView_p2r9g_b11_01_002fbecc_ptr, frame.slot_a0)->ptr_0)->voidptr_0), &frame.slot_68);
      FUN_003b7ef8(frame.slot_74, &frame.slot_5c);
      FUN_c4f7_003b7ecc(&frame.slot_80, frame.slot_74, ((u8 *) (&frame.slot_a0)) + 4);
      frame.slot_50 = frame.slot_80;
      frame.slot_4c = frame.slot_7c;
      frame.slot_48 = frame.slot_78;
      frame.slot_44 = rate_f;
    }
    pair_b0 = FUN_003a8248(&frame.slot_50, object);
    GT_STORE_P(frame.slot_b0 , (LocalView_p2r9g_b11_01_002fbecc_fval *) gt_ptr_from_u32((u32) pair_b0));
    record_ptr = (LocalView_p2r9g_b11_01_002fbecc_fval *) ((__INTPTR_TYPE__) (pair_b0 >> 0x20));
    item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_01_002fbecc_fval, frame.slot_b0);
    delta_f = item_ptr->f32_c;
    value_f = item_ptr->f32_0;
    rate_f = item_ptr->f32_4;
    scale_f = item_ptr->f32_8;
    ratio_f = record_ptr->f32_c;
    weight_f = record_ptr->f32_0;
    factor_f = record_ptr->f32_4;
    time_f = record_ptr->f32_8;
    owner_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_01_002fbecc_fval10, object->ptr_d8);
    object->f32_0 = GenAddF(GenAddF(GenSubF(GenMulF(rate_f, time_f), GenMulF(scale_f, factor_f)), GenMulF(value_f, ratio_f)), GenMulF(delta_f, weight_f));
    object->f32_4 = GenAddF(GenAddF(GenSubF(GenMulF(scale_f, weight_f), GenMulF(value_f, time_f)), GenMulF(rate_f, ratio_f)), GenMulF(delta_f, factor_f));
    object->f32_8 = GenAddF(GenAddF(GenSubF(GenMulF(value_f, factor_f), GenMulF(rate_f, weight_f)), GenMulF(scale_f, ratio_f)), GenMulF(delta_f, time_f));
    object->f32_c = GenSubF(GenSubF(GenSubF(GenMulF(delta_f, ratio_f), GenMulF(value_f, weight_f)), GenMulF(rate_f, factor_f)), GenMulF(scale_f, time_f));
    GT_STORE_P(frame.slot_c4 , 0);
    delta = 0;
    frame.slot_40 = pair_b0;
    if (owner_ptr->s16_7e != 0)
    {
      offset = 0x80;
      do
      {
        node_ptr = (void *) FUN_002ff124(((u8 *) owner_ptr) + offset);
        delta = delta + 1;
        offset = offset + 0x200;
        if ((GT_LOAD_P(LocalView_p2r9g_b11_01_002fbecc_tmp, frame.slot_c4) != 0) && (!((node_ptr->f32_4) < (GT_LOAD_P(LocalView_p2r9g_b11_01_002fbecc_tmp, frame.slot_c4)->f32_4))))
        {
          node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_01_002fbecc_tmp, frame.slot_c4);
        }
        owner_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_01_002fbecc_fval10, object->ptr_d8);
        GT_STORE_P(frame.slot_c4 , (void *) node_ptr);
      }
      while (delta < ((s32) ((u32) owner_ptr->u16_7e)));
    }
    result = FUN_00441d7c(&frame.slot_c4);
    frame.slot_b8 = FUN_3db4_003aa278(object, result);
    frame.slot_40 = frame.slot_b8;
    FUN_2d65_003a8284(frame.slot_8c, (s32) frame.slot_b8, (s32) (((u64) frame.slot_b8) >> 0x20));
    frame.slot_c0 = FUN_003d8cb8(((void *) object) + 0x20, frame.slot_8c);
    frame.slot_40 = frame.slot_c0;
    FUN_2d65_003aa2fc(&frame.slot_68, (s32) frame.slot_c0, (s32) (((u64) frame.slot_c0) >> 0x20));
    frame.slot_58 = gt_fpu_from_bits((u32) (__UINTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9g_b11_01_002fbecc_fval10, object->ptr_b4));
    frame.slot_54 = object->f32_b8;
    frame.slot_5c = object->f32_b0;
    value_f = (float) thunk_FUN_003b7e94(&frame.slot_68, &frame.slot_5c);
    GT_STORE_P(object->ptr_24 , (void *) (__UINTPTR_TYPE__) gt_fpu_bits(GenSubF(gt_fpu_from_bits((u32) (__UINTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9g_b11_01_002fbecc_fval10, object->ptr_24)), GenDivF(GenAddF(value_f, object->f32_bc), gt_fpu_from_bits((u32) (__UINTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9g_b11_01_002fbecc_fval10, object->ptr_b4))))));
    FUN_002fbcf4(object);
  }
  return;
}
