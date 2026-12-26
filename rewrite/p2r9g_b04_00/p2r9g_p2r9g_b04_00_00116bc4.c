/* GT PSP EBOOT 0x00116bc4 - leaf helper */
#include "p2r9g_b04_00.h"
void p2r9g_p2r9g_b04_00_00116bc4(Arg0Object_057097 *value, Arg1Object_f59df0 *value2)
{
  Frame_00116bc4 frame;
  u8 state;
  LocalView_p2r9g_b04_00_00116bc4_ptr *object_ptr;
  s32 status;
  s32 mode;
  s32 flag;
  s32 kind;
  LocalView_p2r9g_b04_00_00116bc4_tmp5 *item_ptr;
  LocalView_p2r9g_b04_00_00116bc4_tmp6 *node_ptr;
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  float weight_f;
  float delta_f;
  node_ptr = (void *) GT_LOAD_P(void, value->voidptr_1f8);
  value_f = (float) FUN_00116698(node_ptr);
  scale_f = (float) FUN_00116874(node_ptr);
  ratio_f = (float) FUN_00116864(node_ptr);
  item_ptr = (void *) GT_LOAD_P(void, value->voidptr_1fc);
  if (((item_ptr == ((void *) ((__INTPTR_TYPE__) 1))) || (item_ptr == ((void *) ((__INTPTR_TYPE__) 3)))) || (item_ptr == ((void *) ((__INTPTR_TYPE__) 4))))
  {
    object_ptr = (void *) FUN_001220f4(value);
    factor_f = (float) GT_LOAD_FN(Vcall_00116bc4_1, GT_LOAD_P(Vtable_00116bc4_ptr, object_ptr->ptr_0)->ptr_30)(object_ptr, 0);
    weight_f = (float) GT_LOAD_FN(Vcall_00116bc4_1, GT_LOAD_P(Vtable_00116bc4_ptr, object_ptr->ptr_0)->ptr_30)(object_ptr, 4);
    delta_f = (float) GT_LOAD_FN(Vcall_00116bc4_1, GT_LOAD_P(Vtable_00116bc4_ptr, object_ptr->ptr_0)->ptr_30)(object_ptr, 8);
    frame.slot_5c = GT_LOAD_FN(Vcall_00116bc4_2, GT_LOAD_P(Vtable_00116bc4_ptr, object_ptr->ptr_0)->ptr_28)(object_ptr, 0x19);
    frame.slot_60 = GT_LOAD_FN(Vcall_00116bc4_2, GT_LOAD_P(Vtable_00116bc4_ptr, object_ptr->ptr_0)->ptr_28)(object_ptr, 0x1a);
    item_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00116bc4_2, GT_LOAD_P(Vtable_00116bc4_ptr, object_ptr->ptr_0)->ptr_28)(object_ptr, 1));
    status = GT_LOAD_FN(Vcall_00116bc4_2, GT_LOAD_P(Vtable_00116bc4_ptr, object_ptr->ptr_0)->ptr_28)(object_ptr, 2);
    mode = GT_LOAD_FN(Vcall_00116bc4_2, GT_LOAD_P(Vtable_00116bc4_ptr, object_ptr->ptr_0)->ptr_28)(object_ptr, 3);
    flag = GT_LOAD_FN(Vcall_00116bc4_2, GT_LOAD_P(Vtable_00116bc4_ptr, object_ptr->ptr_0)->ptr_28)(object_ptr, 4);
    kind = GT_LOAD_FN(Vcall_00116bc4_2, GT_LOAD_P(Vtable_00116bc4_ptr, object_ptr->ptr_0)->ptr_28)(object_ptr, 8);
    node_ptr = (void *) GT_LOAD_P(void, value->voidptr_1f8);
    state = node_ptr->u8_29;
    if (state == 0)
    {
      weight_f = GenMulF(weight_f, -2.0f);
      factor_f = GenMulF(factor_f, 0.7f);
    }
    else
    {
      weight_f = GenMulF(weight_f, -0.2f);
      factor_f = GenMulF(factor_f, 0.2f);
    }
    scale_f = GenAddF(scale_f, factor_f);
    value_f = GenAddF(value_f, weight_f);
    if (item_ptr == 0)
    {
      if (status != 0)
      {
        value_f = GenSubF(value_f, 1.0f);
      }
    }
    else
    {
      value_f = GenAddF(value_f, 1.0f);
    }
    if (flag == 0)
    {
      if (mode != 0)
      {
        scale_f = GenSubF(scale_f, 1.0f);
      }
    }
    else
    {
      scale_f = GenAddF(scale_f, 1.0f);
    }
    if (frame.slot_5c != 0)
    {
      value_f = (float) FUN_00362684(value_f);
    }
    if (frame.slot_60 != 0)
    {
      scale_f = (float) FUN_00362684(scale_f);
    }
    if (kind != 0)
    {
      node_ptr->u8_29 = state ^ 1;
      node_ptr = (void *) GT_LOAD_P(void, value->voidptr_1f8);
    }
    value->f32_200 = value_f;
    ratio_f = GenAddF(ratio_f, GenMulF(delta_f, 0.017453292f));
  }
  else
    if (item_ptr != ((void *) ((__INTPTR_TYPE__) 2)))
  {
    weight_f = (float) FUN_4636_000cebc8(value->f32_200, GT_LOAD_P(u32, value2->ptr_61c));
    value->f32_200 = weight_f;
    delta_f = (float) FUN_000d6460(value2);
    if (GenMulF(delta_f, 0.5f) < GenAbsF(GenSubF(weight_f, value_f)))
    {
      delta_f = value->f32_200;
      weight_f = (float) FUN_000d6460(value2);
      if (delta_f < GenMulF(weight_f, 0.5f))
      {
        weight_f = (float) FUN_000d6460(value2);
        value_f = GenSubF(value_f, weight_f);
      }
      else
      {
        weight_f = (float) FUN_000d6460(value2);
        value_f = GenAddF(value_f, weight_f);
      }
      weight_f = value->f32_200;
    }
    else
    {
      weight_f = value->f32_200;
    }
    node_ptr = (void *) GT_LOAD_P(void, value->voidptr_1f8);
    value_f = GenAddF(value_f, GenMulF(GenSubF(weight_f, value_f), value->f32_204));
  }
  FUN_4820_001166a0(value_f, scale_f, node_ptr);
  FUN_0011687c(ratio_f, value->u32_1f8);
  if (value->s32_1fc == 3)
  {
    FUN_00116884(gt_fpu_from_bits(0), gt_fpu_from_bits(0x3de147ae), gt_fpu_from_bits(0), value->u32_1f8);
    item_ptr = (void *) GT_LOAD_P(void, value->voidptr_1f8);
  }
  else
    if (value->s32_1fc == 4)
  {
    FUN_00116884(gt_fpu_from_bits(0xba095d0b), gt_fpu_from_bits(0x3e570a3d), gt_fpu_from_bits(0x39302928), value->u32_1f8);
    item_ptr = (void *) GT_LOAD_P(void, value->voidptr_1f8);
  }
  else
  {
    FUN_00116884(gt_fpu_from_bits(0), gt_fpu_from_bits(0), gt_fpu_from_bits(0), value->u32_1f8);
    item_ptr = (void *) GT_LOAD_P(void, value->voidptr_1f8);
  }
  GT_STORE_P(item_ptr->ptr_8 , (void *) value2);
  FUN_0012232c(GT_LOAD_P(void, value->voidptr_1f8), ((void *) value) + 0x10);
  frame.slot_64 = 0x3f800000;
  frame.slot_70 = 0;
  frame.slot_6c = 0;
  frame.slot_68 = 0;
  FUN_00346774(((void *) value) + 0x1e4, ((void *) value) + 0x10, &frame.slot_70);
  return;
}
