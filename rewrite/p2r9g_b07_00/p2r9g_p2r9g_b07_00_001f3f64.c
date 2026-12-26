/* GT PSP EBOOT 0x001f3f64 - leaf helper */
#include "p2r9g_b07_00.h"
void p2r9g_p2r9g_b07_00_001f3f64(Arg0Object_677917 *value)
{
  Frame_001f3f64 frame;
  s32 offset;
  void *aux_ptr;
  void *temp_ptr;
  LocalView_p2r9g_b07_00_001f3f64_fval *object_ptr;
  s32 state;
  LocalView_p2r9g_b07_00_001f3f64_ptr *item_ptr;
  FnPtr_001f3f64_ptr2 word;
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  float weight_f;
  void *call_ptr;
  u32 result;
  void *data_ptr;
  if (value->s32_b4 == 0)
  {
    return;
  }
  offset = FUN_001d65c0(value, &frame.slot_70);
  if (offset == 0)
  {
    return;
  }
  item_ptr = (void *) GT_LOAD_P(void, value->voidptr_b4);
  data_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(FnPtr_001f3f64_ptr2, GT_LOAD_P(Vtable_001f3f64_ptr, item_ptr->ptr_0)->ptr_38));
  aux_ptr = (void *) FUN_0020b8c8(value);
  ((u32 (*)(void *, void *, void *)) data_ptr)(frame.slot_6c, item_ptr, aux_ptr);
  call_ptr = (void *) FUN_001f3efc(value);
  temp_ptr = (void *) FUN_001f3cb4(value);
  offset = FUN_001f68a0(call_ptr);
  if ((offset == 1) && ((offset = FUN_001f68a0(temp_ptr), offset == 1)))
  {
    FUN_001f7168(frame.slot_6c, 1);
    object_ptr = (void *) FUN_001f5b54(call_ptr, 0);
    ratio_f = GenSubF(1.0f, frame.slot_70);
    value_f = object_ptr->f32_8;
    weight_f = object_ptr->f32_4;
    factor_f = GenMulF(ratio_f, object_ptr->f32_c);
    scale_f = GenMulF(ratio_f, object_ptr->f32_0);
    object_ptr = (void *) FUN_001f5b54(temp_ptr, 0);
    offset = value->s32_7c;
    frame.slot_44 = GenAddF(factor_f, GenMulF(frame.slot_70, object_ptr->f32_c));
    frame.slot_50 = GenAddF(scale_f, GenMulF(frame.slot_70, object_ptr->f32_0));
    frame.slot_4c = GenAddF(GenMulF(ratio_f, weight_f), GenMulF(frame.slot_70, object_ptr->f32_4));
    frame.slot_48 = GenAddF(GenMulF(ratio_f, value_f), GenMulF(frame.slot_70, object_ptr->f32_8));
    frame.slot_40 = GenBitsF32(0xffffffffu);
    if (offset == 1)
    {
      object_ptr = (void *) FUN_001f5b34(frame.slot_6c, 0);
      object_ptr->f32_0 = GenAddF(object_ptr->f32_0, frame.slot_50);
      object_ptr->f32_4 = GenAddF(object_ptr->f32_4, frame.slot_4c);
      object_ptr->f32_8 = GenAddF(object_ptr->f32_8, frame.slot_48);
      object_ptr->f32_c = GenAddF(object_ptr->f32_c, frame.slot_44);
    }
    else
      if (offset == 2)
    {
      object_ptr = (void *) FUN_001f5b34(frame.slot_6c, 0);
      object_ptr->f32_0 = GenMulF(object_ptr->f32_0, frame.slot_50);
      object_ptr->f32_4 = GenMulF(object_ptr->f32_4, frame.slot_4c);
      object_ptr->f32_8 = GenMulF(object_ptr->f32_8, frame.slot_48);
      object_ptr->f32_c = GenMulF(object_ptr->f32_c, frame.slot_44);
    }
    else
    {
      if (offset != 0)
      {
        item_ptr = (void *) GT_LOAD_P(void, value->voidptr_b4);
        goto label_1;
      }
      object_ptr = (void *) FUN_001f5b34(frame.slot_6c, 0);
      if (((void *) object_ptr) != (&frame.slot_50))
      {
        FUN_6c6e_001601c4(object_ptr, &frame.slot_50);
        object_ptr->f32_10 = frame.slot_40;
      }
    }
  }
  else
  {
    offset = FUN_192f_001f68a0(frame.slot_6c);
    if (offset != 4)
    {
      FUN_001f7168(frame.slot_6c, 4);
    }
    offset = 0;
    do
    {
      object_ptr = (void *) FUN_001f5b54(call_ptr, offset);
      ratio_f = GenSubF(1.0f, frame.slot_70);
      value_f = object_ptr->f32_8;
      weight_f = object_ptr->f32_4;
      factor_f = GenMulF(ratio_f, object_ptr->f32_c);
      scale_f = GenMulF(ratio_f, object_ptr->f32_0);
      object_ptr = (void *) FUN_001f5b54(temp_ptr, offset);
      frame.slot_50 = GenAddF(scale_f, object_ptr->f32_0);
      frame.slot_4c = GenAddF(GenMulF(ratio_f, weight_f), object_ptr->f32_4);
      frame.slot_48 = GenAddF(GenMulF(ratio_f, value_f), object_ptr->f32_8);
      frame.slot_44 = GenAddF(factor_f, object_ptr->f32_c);
      state = value->s32_7c;
      frame.slot_40 = GenBitsF32(0xffffffffu);
      if (state == 1)
      {
        object_ptr = (void *) FUN_001f5b34(frame.slot_6c, offset);
        object_ptr->f32_0 = GenAddF(object_ptr->f32_0, frame.slot_50);
        object_ptr->f32_4 = GenAddF(object_ptr->f32_4, frame.slot_4c);
        object_ptr->f32_8 = GenAddF(object_ptr->f32_8, frame.slot_48);
        object_ptr->f32_c = GenAddF(object_ptr->f32_c, frame.slot_44);
      }
      else
        if (state == 2)
      {
        object_ptr = (void *) FUN_001f5b34(frame.slot_6c, offset);
        object_ptr->f32_0 = GenMulF(object_ptr->f32_0, frame.slot_50);
        object_ptr->f32_4 = GenMulF(object_ptr->f32_4, frame.slot_4c);
        object_ptr->f32_8 = GenMulF(object_ptr->f32_8, frame.slot_48);
        object_ptr->f32_c = GenMulF(object_ptr->f32_c, frame.slot_44);
      }
      else
        if ((state == 0) && ((object_ptr = (void *) FUN_001f5b34(frame.slot_6c, offset), ((void *) object_ptr) != (&frame.slot_50))))
      {
        FUN_6c6e_001601c4(object_ptr, &frame.slot_50);
        object_ptr->f32_10 = frame.slot_40;
      }
      offset = offset + 1;
    }
    while (offset != 4);
  }
  item_ptr = (void *) GT_LOAD_P(void, value->voidptr_b4);
  label_1:
  data_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(FnPtr_001f3f64_ptr2, GT_LOAD_P(Vtable_001f3f64_ptr, item_ptr->ptr_0)->ptr_3c));

  result = FUN_73c9_0020b8c8(value);
  ((u32 (*)(void *, u32, void *)) data_ptr)(item_ptr, result, frame.slot_6c);
  FUN_001f5b74(frame.slot_6c);
  return;
}
