/* GT PSP EBOOT 0x0006da7c - leaf helper */
#include "p2r9s_b01_00.h"
#include "../include/gt_fpu.h"
void p2r9s_p2r9s_b01_00_0006da7c(Arg0Object_0f97d0 *value, s32 *object2)
{
  Frame_0006da7c frame;
  s32 offset;
  u32 result;
  LocalView_p2r9s_b01_00_0006da7c_tmp3 *object_ptr;
  LocalView_p2r9s_b01_00_0006da7c_tmp4 *item_ptr;
  LocalView_p2r9s_b01_00_0006da7c_ptr *node_ptr;
  float value_f;
  u32 *aux_ptr;
  u32 word;
  LocalView_p2r9s_b01_00_0006da7c_ptr3 *record_ptr;
  s32 call_result;
  float scale_f;
  float ratio_f;
  float factor_f;
  float weight_f;
  offset = FUN_00066fa8(value->u32_8);
  call_result = offset + 4;
  result = FUN_00067060(value->u32_8, 0);
  object_ptr = (void *) FUN_00067444(value->u32_8, 4);
  item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b01_00_0006da7c_ptr3, value->ptr_c);
  if (object_ptr != 0)
  {
    item_ptr->u32_c = 0;
    item_ptr->u32_10 = 0;
    item_ptr->u32_24 = item_ptr->u32_24 & 0xfffffffc;
    item_ptr->u32_14 = item_ptr->u32_c;
    item_ptr->u32_18 = gt_fpu_bits(GenBitsF32((u32) item_ptr->u32_10));
    item_ptr->u32_1c = gt_fpu_bits(GenBitsF32((u32) item_ptr->u32_c));
    item_ptr->u32_20 = gt_fpu_bits(GenBitsF32((u32) item_ptr->u32_10));
    item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b01_00_0006da7c_ptr3, value->ptr_c);
  }
  record_ptr = (void *) (&value->ptr_c);
  if (item_ptr->f32_18 <= item_ptr->f32_20)
  {
    if (item_ptr->f32_1c == gen_fdata_00571378)
    {
      FUN_00106f20(result, &frame.slot_50);
      GT_LOAD_P(LocalView_p2r9s_b01_00_0006da7c_ptr3, value->ptr_c)->f32_4 = frame.slot_50;
      goto label_1;
    }
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b01_00_0006da7c_ptr3, value->ptr_c);
  }
  else
  {
    label_1:
    object_ptr = (void *) GT_LOAD_P(Vtable_0006da7c_ptr3, record_ptr->ptr_0);

  }
  if ((object_ptr->s32_48 << 0x1e) < 0)
  {
    item_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_6c);
  }
  else
  {
    value_f = FUN_000789d0(call_result);
    object_ptr->f32_30 = value_f;
    object_ptr->u32_34 = 0;
    object_ptr->u32_48 = object_ptr->u32_48 & 0xfffffffc;
    object_ptr->f32_38 = object_ptr->f32_30;
    object_ptr->u32_3c = gt_fpu_bits(GenBitsF32((u32) object_ptr->u32_34));
    object_ptr->f32_40 = object_ptr->f32_30;
    object_ptr->f32_44 = GenBitsF32((u32) object_ptr->u32_34);
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b01_00_0006da7c_ptr3, value->ptr_c);
    item_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_6c);
  }
  if (((s32) (((u32) ((__UINTPTR_TYPE__) item_ptr)) << 0x1e)) < 0)
  {
    (void) object_ptr;
  }
  else
  {
    value_f = FUN_000789e0(call_result);
    object_ptr->f32_54 = value_f;
    object_ptr->u32_58 = 0;
    object_ptr->u32_6c = object_ptr->u32_6c & 0xfffffffc;
    object_ptr->f32_5c = object_ptr->f32_54;
    object_ptr->u32_60 = gt_fpu_bits(GenBitsF32((u32) object_ptr->u32_58));
    object_ptr->f32_64 = object_ptr->f32_54;
    object_ptr->f32_68 = GenBitsF32((u32) object_ptr->u32_58);
    (void) object_ptr;
  }
  scale_f = (float) GT_LOAD_FN(Vcall_0006da7c_1, GT_LOAD_P(Vtable_0006da7c_ptr3, *(GT_PTR32(Vtable_0006da7c_ptr3) *) object2)->ptr_1c)(object2);
  ratio_f = (float) FUN_000670f8(value->u32_8);
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b01_00_0006da7c_ptr3, value->ptr_c);
  factor_f = object_ptr->f32_20;
  scale_f = GenMulF(GenMulF(scale_f, ratio_f), 60.0f);
  if (object_ptr->f32_18 <= factor_f)
  {
    object_ptr->f32_1c = GenBitsF32((u32) object_ptr->u32_14);
    object_ptr->u32_24 = (object_ptr->u32_24 & 0xfffffffc) | ((object_ptr->u32_24 & 1) << 1);
  }
  else
  {
    word = object_ptr->u32_24;
    ratio_f = GenDivF(factor_f, object_ptr->f32_18);
    if (((s32) (word << 0x1d)) < 0)
    {
      ratio_f = (float) FUN_00362524(GenMulF(GenSubF(ratio_f, 0.5f), 3.1415927f));
      ratio_f = GenMulF(GenAddF(ratio_f, 1.0f), 0.5f);
    }
    weight_f = object_ptr->f32_c;
    ratio_f = (float) fn_str_hbinaryreader_00363720(ratio_f, gt_fpu_from_bits(object_ptr->u32_8));
    object_ptr->u32_24 = word | 2;
    object_ptr->f32_1c = GenAddF(weight_f, GenMulF(ratio_f, GenSubF(object_ptr->f32_14, weight_f)));
    if ((word & 1) == 0)
    {
      object_ptr->f32_20 = GenAddF(scale_f, factor_f);
    }
    else
    {
      object_ptr->u32_24 = (word & 0xfffffffe) | 2;
    }
  }
  ratio_f = object_ptr->f32_44;
  if (object_ptr->f32_3c <= ratio_f)
  {
    object_ptr->f32_40 = object_ptr->f32_38;
    object_ptr->u32_48 = (object_ptr->u32_48 & 0xfffffffc) | ((object_ptr->u32_48 & 1) << 1);
  }
  else
  {
    word = object_ptr->u32_48;
    factor_f = GenDivF(ratio_f, object_ptr->f32_3c);
    if (((s32) (word << 0x1d)) < 0)
    {
      factor_f = (float) FUN_00362524(GenMulF(GenSubF(factor_f, 0.5f), 3.1415927f));
      factor_f = GenMulF(GenAddF(factor_f, 1.0f), 0.5f);
    }
    weight_f = object_ptr->f32_30;
    factor_f = (float) fn_str_hbinaryreader_00363720(factor_f, gt_fpu_from_bits(object_ptr->u32_2c));
    object_ptr->u32_48 = word | 2;
    object_ptr->f32_40 = GenAddF(weight_f, GenMulF(factor_f, GenSubF(object_ptr->f32_38, weight_f)));
    if ((word & 1) == 0)
    {
      object_ptr->f32_44 = GenAddF(scale_f, ratio_f);
    }
    else
    {
      object_ptr->u32_48 = (word & 0xfffffffe) | 2;
    }
  }
  ratio_f = object_ptr->f32_68;
  if (object_ptr->f32_60 <= ratio_f)
  {
    object_ptr->f32_64 = object_ptr->f32_5c;
    object_ptr->u32_6c = (object_ptr->u32_6c & 0xfffffffc) | ((object_ptr->u32_6c & 1) << 1);
  }
  else
  {
    word = object_ptr->u32_6c;
    factor_f = GenDivF(ratio_f, object_ptr->f32_60);
    if (((s32) (word << 0x1d)) < 0)
    {
      factor_f = (float) FUN_00362524(GenMulF(GenSubF(factor_f, 0.5f), 3.1415927f));
      factor_f = GenMulF(GenAddF(factor_f, 1.0f), 0.5f);
    }
    weight_f = object_ptr->f32_54;
    factor_f = (float) fn_str_hbinaryreader_00363720(factor_f, gt_fpu_from_bits(object_ptr->u32_50));
    object_ptr->u32_6c = word | 2;
    object_ptr->f32_64 = GenAddF(weight_f, GenMulF(factor_f, GenSubF(object_ptr->f32_5c, weight_f)));
    if ((word & 1) == 0)
    {
      object_ptr->f32_68 = GenAddF(scale_f, ratio_f);
    }
    else
    {
      object_ptr->u32_6c = (word & 0xfffffffe) | 2;
    }
  }
  object_ptr = (void *) FUN_000669a0(value->u32_4, 5);
  if (object_ptr != 0)
  {
    FUN_0006b8cc(object_ptr);
    FUN_0006b8e4(object_ptr);
    node_ptr = (void *) FUN_0006b8d4(object_ptr);
    if (node_ptr != 0)
    {
      object_ptr = (void *) FUN_00067444(value->u32_8, 4);
      if (object_ptr != 0)
      {
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b01_00_0006da7c_ptr3, value->ptr_c);
        goto label_2;
      }
      frame.slot_44 = 0;
      GT_LOAD_FN(Vcall_0006da7c_2, GT_LOAD_P(Vtable_0006da7c_ptr, node_ptr->ptr_0)->ptr_b4)(node_ptr, &frame.slot_50);
      FUN_00078a78(call_result, &frame.slot_50);
      GT_LOAD_FN(Vcall_0006da7c_3, GT_LOAD_P(Vtable_0006da7c_ptr, node_ptr->ptr_0)->ptr_b8)(node_ptr, 1, &frame.slot_50);
      FUN_00078aa0(call_result, &frame.slot_50);
      GT_LOAD_FN(Vcall_0006da7c_3, GT_LOAD_P(Vtable_0006da7c_ptr, node_ptr->ptr_0)->ptr_b8)(node_ptr, 3, &frame.slot_50);
      FUN_00078ac8(call_result, &frame.slot_50);
      GT_LOAD_FN(Vcall_0006da7c_3, GT_LOAD_P(Vtable_0006da7c_ptr, node_ptr->ptr_0)->ptr_b8)(node_ptr, 2, &frame.slot_50);
      FUN_0007890c(call_result, &frame.slot_50);
      aux_ptr = (void *) gen_arru32_0048518c;
      (void) item_ptr;
      object_ptr = 0;
      while (1)
      {
        word = *aux_ptr;
        aux_ptr = (u32 *) (((u8 *) aux_ptr) + 4);
        GT_LOAD_FN(Vcall_0006da7c_3, GT_LOAD_P(Vtable_0006da7c_ptr, node_ptr->ptr_0)->ptr_b8)(node_ptr, word, &frame.slot_50);
        FUN_00078914(call_result, object_ptr, &frame.slot_50);
        if ((((void *) object_ptr) + 1) == ((void *) ((__INTPTR_TYPE__) 6)))
          break;
        (void) item_ptr;
        object_ptr = ((void *) object_ptr) + 1;
      }

      scale_f = (float) GT_LOAD_FN(Vcall_0006da7c_1, GT_LOAD_P(Vtable_0006da7c_ptr, node_ptr->ptr_0)->ptr_bc)(node_ptr);
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b01_00_0006da7c_ptr3, value->ptr_c);
      if (scale_f < 0.0f)
        goto label_2;
      object_ptr->f32_4 = scale_f;
    }
  }
  label_2:
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b01_00_0006da7c_ptr3, value->ptr_c);
  frame.slot_50 = GenAddF(object_ptr->f32_4, object_ptr->f32_1c);

  frame.slot_4c = frame.slot_50;
  frame.slot_48 = frame.slot_50;
  FUN_00106ef8(result, &frame.slot_50);
  FUN_000789f8(offset, &frame.slot_50);
  FUN_00078998(GenAddF(((LocalView_p2r9s_b01_00_NestedView_0006da7c_2 *) GT_LOAD_P(Vtable_0006da7c_ptr3, record_ptr->ptr_0))->f32_28, ((LocalView_p2r9s_b01_00_NestedView_0006da7c_2 *) GT_LOAD_P(Vtable_0006da7c_ptr3, record_ptr->ptr_0))->f32_40), call_result);
  FUN_000789c8(GenAddF(((LocalView_p2r9s_b01_00_NestedView_0006da7c_2 *) GT_LOAD_P(Vtable_0006da7c_ptr3, record_ptr->ptr_0))->f32_4c, ((LocalView_p2r9s_b01_00_NestedView_0006da7c_2 *) GT_LOAD_P(Vtable_0006da7c_ptr3, record_ptr->ptr_0))->f32_64), call_result);
  return;
}
