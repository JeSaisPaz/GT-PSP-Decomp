/* GT PSP EBOOT 0x00201214 - leaf helper */
#include "p2r9g_b08_00.h"
void p2r9g_p2r9g_b08_00_00201214(Arg0Object_677917 *value)
{
  Frame_00201214 frame;
  s32 state;
  LocalView_p2r9g_b08_00_00201214_fval *object_ptr;
  u32 result;
  u32 call_result;
  FnPtr_00201214_ptr word;
  LocalView_p2r9g_b08_00_00201214_ptr2 *item_ptr;
  FnPtr_00201214_ptr3 data_word;
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  float weight_f;
  if ((value->s32_b4 != 0) && ((state = FUN_001d65c0(value, frame.slot_e0), state != 0)))
  {
    object_ptr = (void *) FUN_002011a4(value);
    ratio_f = GenSubF(1.0f, frame.slot_e0[0]);
    value_f = object_ptr->f32_8;
    weight_f = object_ptr->f32_4;
    factor_f = GenMulF(ratio_f, object_ptr->f32_c);
    scale_f = GenMulF(ratio_f, object_ptr->f32_0);
    object_ptr = (void *) FUN_00200f44(value);
    state = value->s32_7c;
    frame.slot_44 = GenAddF(factor_f, GenMulF(frame.slot_e0[0], object_ptr->f32_c));
    frame.slot_50 = GenAddF(scale_f, GenMulF(frame.slot_e0[0], object_ptr->f32_0));
    frame.slot_4c = GenAddF(GenMulF(ratio_f, weight_f), GenMulF(frame.slot_e0[0], object_ptr->f32_4));
    frame.slot_48 = GenAddF(GenMulF(ratio_f, value_f), GenMulF(frame.slot_e0[0], object_ptr->f32_8));
    frame.slot_40 = 0xffffffff;
    if (state == 1)
    {
      data_word = (FnPtr_00201214_ptr3) ((__INTPTR_TYPE__) GT_LOAD_FN(FnPtr_00201214_ptr3, GT_LOAD_P(Vtable_00201214_obj1, ((LocalView_p2r9g_b08_00_00201214_obj1 *) GT_LOAD_P(void, value->voidptr_b4))->ptr_0)->ptr_3c));
      result = FUN_0020b8c8(value);
      item_ptr = (void *) GT_LOAD_P(void, value->voidptr_b4);
      word = (FnPtr_00201214_ptr) ((__INTPTR_TYPE__) GT_LOAD_FN(FnPtr_00201214_ptr, GT_LOAD_P(Vtable_00201214_ptr2, item_ptr->ptr_0)->ptr_38));
      call_result = FUN_0020b8c8(value);
      (*word)(&frame.slot_90, item_ptr, call_result);
      frame.slot_70 = GenAddF(frame.slot_90, frame.slot_50);
      frame.slot_6c = GenAddF(frame.slot_8c, frame.slot_4c);
      frame.slot_68 = GenAddF(frame.slot_88, frame.slot_48);
      frame.slot_64 = GenAddF(frame.slot_84, frame.slot_44);
      frame.slot_60 = 0xffffffff;
      (*data_word)(item_ptr, result, &frame.slot_70);
    }
    else
      if (state == 2)
    {
      data_word = (FnPtr_00201214_ptr3) ((__INTPTR_TYPE__) GT_LOAD_FN(FnPtr_00201214_ptr3, GT_LOAD_P(Vtable_00201214_obj1, ((LocalView_p2r9g_b08_00_00201214_obj1 *) GT_LOAD_P(void, value->voidptr_b4))->ptr_0)->ptr_3c));
      result = FUN_0020b8c8(value);
      item_ptr = (void *) GT_LOAD_P(void, value->voidptr_b4);
      word = (FnPtr_00201214_ptr) ((__INTPTR_TYPE__) GT_LOAD_FN(FnPtr_00201214_ptr, GT_LOAD_P(Vtable_00201214_ptr2, item_ptr->ptr_0)->ptr_38));
      call_result = FUN_0020b8c8(value);
      (*word)(&frame.slot_d0, item_ptr, call_result);
      frame.slot_b0 = GenMulF(frame.slot_d0, frame.slot_50);
      frame.slot_ac = GenMulF(frame.slot_cc, frame.slot_4c);
      frame.slot_a8 = GenMulF(frame.slot_c8, frame.slot_48);
      frame.slot_a4 = GenMulF(frame.slot_c4, frame.slot_44);
      frame.slot_a0 = 0xffffffff;
      (*data_word)(item_ptr, result, &frame.slot_b0);
    }
    else
      if (state == 0)
    {
      item_ptr = (void *) GT_LOAD_P(void, value->voidptr_b4);
      word = (FnPtr_00201214_ptr) ((__INTPTR_TYPE__) GT_LOAD_FN(FnPtr_00201214_ptr, GT_LOAD_P(Vtable_00201214_ptr2, item_ptr->ptr_0)->ptr_3c));
      result = FUN_0020b8c8(value);
      (*word)(item_ptr, result, &frame.slot_50);
    }
  }
  return;
}
