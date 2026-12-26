/* GT PSP EBOOT 0x0010dfac - leaf helper */
#include "p2r9g_b04_00.h"
#include "../include/gt_fpu.h"
void fn_str_backfire_0010dfac(Arg0Object_7eae88 *value, u32 value2, Arg2Object_155447 *object3)
{
  Frame_0010dfac frame;
  u8 result;
  s8 state;
  LocalView_p2r9g_b04_00_0010dfac_tmp *object_ptr;
  LocalView_p2r9g_b04_00_0010dfac_ptr *item_ptr;
  LocalView_p2r9g_b04_00_0010dfac_tmp2 *node_ptr;
  LocalView_p2r9g_b04_00_0010dfac_ptr2 *record_ptr;
  void *cursor;
  void *scan_ptr;
  void *walk_ptr;
  s32 offset;
  u32 word;
  u32 data_word;
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  float weight_f;
  float delta_f;
  float time_f;
  float rate_f;
  u8 *value_bytes = (u8 *) value;
  FUN_003304e0(value);
  if (value->u8_28 == '\0')
  {
    result = GT_LOAD_FN(Vcall_0010dfac_2, GT_LOAD_P(Vtable_0010dfac_object3, object3->ptr_0)->ptr_38)(object3);
    value->u8_2b = result;
    GT_LOAD_FN(Vcall_0010dfac_3, GT_LOAD_P(Vtable_0010dfac_object3, object3->ptr_0)->ptr_110)(object3, frame.slot_8c);
    value->f32_19c = GenBitsF32((u32) frame.slot_84);
    value->f32_198 = GenBitsF32((u32) frame.slot_88);
    value->f32_1a0 = (float) frame.slot_80;
    value->f32_1a4 = (float) frame.slot_7e;
    value->f32_1a8 = GenBitsF32((u32) 0x3f800000);
    object_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_0010dfac_4, GT_LOAD_P(Vtable_0010dfac_object3, object3->ptr_0)->ptr_88)(object3));
    if (((u32) (((s32) ((__INTPTR_TYPE__) ((void *) object_ptr))) - 2)) < 2)
    {
      word = 0x3fa00000;
      record_ptr = (void *) gen_arru32_004edbfc;
    }
    else
    {
      record_ptr = (void *) gen_arru32_004edbf0;
      word = 0xbfa00000;
    }
    value->u32_7b4 = 0;
    value->f32_7bc = GenBitsF32((u32) word);
    value->f32_7b8 = GenBitsF32((u32) 0x3f000000);
    value->f32_7c0 = GenBitsF32((u32) record_ptr->u32_0);
    value->f32_7c4 = GenBitsF32((u32) record_ptr->u32_4);
    value->f32_7c8 = GenBitsF32((u32) record_ptr->u32_8);
    value->u8_30 = 1;
    value->f32_7cc = GenBitsF32((u32) 0);
    value->f32_7d0 = GenBitsF32((u32) 0x3e800000);
    value->f32_7d4 = GenBitsF32((u32) 0x40100000);
    value->f32_7d8 = GenBitsF32((u32) 0);
    value->f32_7e0 = GenBitsF32((u32) 0x3f800000);
    value->f32_7dc = GenBitsF32((u32) 0);
    object_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_0010dfac_4, GT_LOAD_P(Vtable_0010dfac_object3, object3->ptr_0)->ptr_ac)(object3));
    if (object_ptr != 0)
    {
      weight_f = 0.0f;
      cursor = 0;
      scale_f = 0.0f;
      rate_f = 0.0f;
      time_f = 0.0f;
      delta_f = 0.0f;
      ratio_f = 0.0f;
      factor_f = 0.0f;
      value_f = 0.0f;
      node_ptr = (void *) GT_LOAD_P(Vtable_0010dfac_object3, object3->ptr_0);
      while (1)
      {
        GT_LOAD_FN(Vcall_0010dfac_5, GT_LOAD_P(Vtable_0010dfac_object3, object3->ptr_0)->ptr_b0)(object3, &frame.slot_a4, cursor);
        if (frame.slot_a4 <= ratio_f)
        {
          ratio_f = frame.slot_a4;
        }
        if (delta_f < frame.slot_a4)
        {
          delta_f = frame.slot_a4;
        }
        if (rate_f < frame.slot_a0)
        {
          rate_f = frame.slot_a0;
        }
        if (weight_f < frame.slot_9c)
        {
          weight_f = frame.slot_9c;
        }
        if (frame.slot_98 <= value_f)
        {
          value_f = frame.slot_98;
        }
        if (factor_f < frame.slot_98)
        {
          factor_f = frame.slot_98;
        }
        if (time_f < frame.slot_94)
        {
          time_f = frame.slot_94;
        }
        if (scale_f < frame.slot_90)
        {
          scale_f = frame.slot_90;
        }
        cursor = ((u8 *) cursor) + 1;
        if (object_ptr == cursor)
          break;
        node_ptr = (void *) GT_LOAD_P(Vtable_0010dfac_object3, object3->ptr_0);
      }

      frame.slot_b0 = GenMulF(GenAddF(factor_f, value_f), 0.5f);
      value->u8_30 = 1;
      value->f32_7cc = GenMulF(GenAddF(ratio_f, delta_f), 0.5f);
      value->f32_7d4 = weight_f;
      value->f32_7d0 = rate_f;
      frame.slot_ac = time_f;
      frame.slot_a8 = scale_f;
      value_f = (float) FUN_00346720(&frame.slot_b0);
      FUN_003465e8(GenDivF(1.0f, GenSqrtF(value_f)), &frame.slot_b0);
      value->f32_7dc = frame.slot_ac;
      value->f32_7d8 = frame.slot_b0;
      value->f32_7e0 = frame.slot_a8;
    }
    data_word = 0x3f800000;
    word = 0;
    if (value->s8_30 != '\x01')
    {
      word = 0x3f3504f3;
      data_word = 0x3f3504f3;
    }
    value->f32_11c = GenBitsF32((u32) data_word);
    value->f32_120 = GenBitsF32((u32) word);
    value->f32_190 = GenBitsF32((u32) 0x3f333333);
    value->f32_130 = GenBitsF32((u32) 0x3f333333);
    value->f32_148 = GenBitsF32((u32) 0x3f333333);
    value->f32_160 = GenBitsF32((u32) 0x3f333333);
    value->f32_178 = GenBitsF32((u32) 0x3f333333);
    FUN_0010ded8(value2, &value->voidptr_d4, ((void *) value) + 0x44);
    if (GT_LOAD_P(void, value->voidptr_d4) == 0)
    {
      state = value->s8_30;
    }
    else
    {
      GT_LOAD_FN(Vcall_0010dfac_1, GT_LOAD_P(Vtable_0010dfac_obj1, ((LocalView_p2r9g_b04_00_0010dfac_obj1 *) GT_LOAD_P(void, value->voidptr_d4))->ptr_0)->ptr_18)(0.5f, (void *) GT_LOAD_P(void, value->voidptr_d4));
      GT_LOAD_FN(Vcall_0010dfac_1, GT_LOAD_P(Vtable_0010dfac_obj1, ((LocalView_p2r9g_b04_00_0010dfac_obj1 *) GT_LOAD_P(void, value->voidptr_d4))->ptr_0)->ptr_1c)(180.0f, (void *) GT_LOAD_P(void, value->voidptr_d4));
      GT_LOAD_FN(Vcall_0010dfac_1, GT_LOAD_P(Vtable_0010dfac_obj1, ((LocalView_p2r9g_b04_00_0010dfac_obj1 *) GT_LOAD_P(void, value->voidptr_d4))->ptr_0)->ptr_20)(270.0f, (void *) GT_LOAD_P(void, value->voidptr_d4));
      GT_LOAD_FN(Vcall_0010dfac_1, GT_LOAD_P(Vtable_0010dfac_obj1, ((LocalView_p2r9g_b04_00_0010dfac_obj1 *) GT_LOAD_P(void, value->voidptr_d4))->ptr_0)->ptr_2c)(2.0f, (void *) GT_LOAD_P(void, value->voidptr_d4));
      state = value->s8_30;
    }
    if (state < '\x01')
    {
      state = value->s8_31;
    }
    else
    {
      node_ptr = 0;
      object_ptr = ((void *) value) + 0xd0;
      do
      {
        FUN_0010ded8(value2, &object_ptr->ptr_c, ((void *) value) + 0x68);
        item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b04_00_0010dfac_ptr, object_ptr->ptr_c);
        node_ptr = (LocalView_p2r9g_b04_00_0010dfac_tmp2 *) (((u8 *) node_ptr) + 1);
        if (item_ptr != 0)
        {
          GT_LOAD_FN(Vcall_0010dfac_7, GT_LOAD_P(Vtable_0010dfac_ptr, item_ptr->ptr_0)->ptr_18)(0.31f, item_ptr);
          GT_LOAD_FN(Vcall_0010dfac_1, GT_LOAD_P(Vtable_0010dfac_obj2, ((LocalView_p2r9g_b04_00_0010dfac_obj2 *) GT_LOAD_P(LocalView_p2r9g_b04_00_0010dfac_ptr, object_ptr->ptr_c))->ptr_0)->ptr_1c)(135.0f, (void *) GT_LOAD_P(LocalView_p2r9g_b04_00_0010dfac_ptr, object_ptr->ptr_c));
          GT_LOAD_FN(Vcall_0010dfac_1, GT_LOAD_P(Vtable_0010dfac_obj2, ((LocalView_p2r9g_b04_00_0010dfac_obj2 *) GT_LOAD_P(LocalView_p2r9g_b04_00_0010dfac_ptr, object_ptr->ptr_c))->ptr_0)->ptr_20)(225.0f, (void *) GT_LOAD_P(LocalView_p2r9g_b04_00_0010dfac_ptr, object_ptr->ptr_c));
          GT_LOAD_FN(Vcall_0010dfac_1, GT_LOAD_P(Vtable_0010dfac_obj2, ((LocalView_p2r9g_b04_00_0010dfac_obj2 *) GT_LOAD_P(LocalView_p2r9g_b04_00_0010dfac_ptr, object_ptr->ptr_c))->ptr_0)->ptr_2c)(2.0f, (void *) GT_LOAD_P(LocalView_p2r9g_b04_00_0010dfac_ptr, object_ptr->ptr_c));
        }
        object_ptr = (LocalView_p2r9g_b04_00_0010dfac_tmp *) (((u8 *) object_ptr) + 8);
      }
      while (((s32) (__INTPTR_TYPE__) node_ptr) < value->s8_30);
      state = value->s8_31;
    }
    value->f32_114 = gen_arrf32_004edb10[state * 2];
    value->f32_118 = gen_arrf32_004edb10[(state * 2) + 1];
    FUN_0010ded8(value2, (Arg0Object_7eae88 *) (value_bytes + 0xe4), (Arg0Object_7eae88 *) (value_bytes + 0x8c));
    if (GT_LOAD_P(void, value->voidptr_e4) == 0)
    {
      object_ptr = (void *) GT_LOAD_P(Vtable_0010dfac_object3, object3->ptr_0);
    }
    else
    {
      GT_LOAD_FN(Vcall_0010dfac_1, GT_LOAD_P(Vtable_0010dfac_obj3, ((LocalView_p2r9g_b04_00_0010dfac_obj3 *) GT_LOAD_P(void, value->voidptr_e4))->ptr_0)->ptr_2c)(0.5f, (void *) GT_LOAD_P(void, value->voidptr_e4));
      object_ptr = (void *) GT_LOAD_P(Vtable_0010dfac_object3, object3->ptr_0);
    }
    value_f = (float) GT_LOAD_FN(Vcall_0010dfac_6, GT_LOAD_P(Vtable_0010dfac_object3, object3->ptr_0)->ptr_f0)(object3);
    value_f = GenMulF(value_f, 0.02f);
    scale_f = (float) FUN_003807a8(value_f);
    scale_f = (float) FUN_00380954(GenMulF(GenMulF(scale_f, 0.3f), 2.3025851f));
    value->f32_7b0 = GenDivF(scale_f, GenMulF(GenMulF(value_f, value_f), frame.slot_7c));
    FUN_0010df48(value2, (Arg0Object_7eae88 *) (value_bytes + 0xec), gen_str_0049d9e8);
    if (GT_LOAD_P(void, value->voidptr_ec) != 0)
    {
      GT_LOAD_FN(Vcall_0010dfac_1, GT_LOAD_P(Vtable_0010dfac_obj4, ((LocalView_p2r9g_b04_00_0010dfac_obj4 *) GT_LOAD_P(void, value->voidptr_ec))->ptr_0)->ptr_18)(0.5f, (void *) GT_LOAD_P(void, value->voidptr_ec));
      GT_LOAD_FN(Vcall_0010dfac_1, GT_LOAD_P(Vtable_0010dfac_obj4, ((LocalView_p2r9g_b04_00_0010dfac_obj4 *) GT_LOAD_P(void, value->voidptr_ec))->ptr_0)->ptr_1c)(90.0f, (void *) GT_LOAD_P(void, value->voidptr_ec));
      GT_LOAD_FN(Vcall_0010dfac_1, GT_LOAD_P(Vtable_0010dfac_obj4, ((LocalView_p2r9g_b04_00_0010dfac_obj4 *) GT_LOAD_P(void, value->voidptr_ec))->ptr_0)->ptr_20)(270.0f, (void *) GT_LOAD_P(void, value->voidptr_ec));
    }
    FUN_0010df48(value2, (Arg0Object_7eae88 *) (value_bytes + 0xf4), gen_str_0049d9f0);
    if (GT_LOAD_P(void, value->voidptr_f4) != 0)
    {
      GT_LOAD_FN(Vcall_0010dfac_1, GT_LOAD_P(Vtable_0010dfac_obj5, ((LocalView_p2r9g_b04_00_0010dfac_obj5 *) GT_LOAD_P(void, value->voidptr_f4))->ptr_0)->ptr_18)(0.5f, (void *) GT_LOAD_P(void, value->voidptr_f4));
      GT_LOAD_FN(Vcall_0010dfac_1, GT_LOAD_P(Vtable_0010dfac_obj5, ((LocalView_p2r9g_b04_00_0010dfac_obj5 *) GT_LOAD_P(void, value->voidptr_f4))->ptr_0)->ptr_1c)(90.0f, (void *) GT_LOAD_P(void, value->voidptr_f4));
      GT_LOAD_FN(Vcall_0010dfac_1, GT_LOAD_P(Vtable_0010dfac_obj5, ((LocalView_p2r9g_b04_00_0010dfac_obj5 *) GT_LOAD_P(void, value->voidptr_f4))->ptr_0)->ptr_20)(270.0f, (void *) GT_LOAD_P(void, value->voidptr_f4));
    }
    FUN_0010df48(value2, (Arg0Object_7eae88 *) (value_bytes + 0xfc), gen_str_0049d9fc);
    if (GT_LOAD_P(void, value->voidptr_fc) != 0)
    {
      GT_LOAD_FN(Vcall_0010dfac_1, GT_LOAD_P(Vtable_0010dfac_obj6, ((LocalView_p2r9g_b04_00_0010dfac_obj6 *) GT_LOAD_P(void, value->voidptr_fc))->ptr_0)->ptr_18)(0.5f, (void *) GT_LOAD_P(void, value->voidptr_fc));
      GT_LOAD_FN(Vcall_0010dfac_1, GT_LOAD_P(Vtable_0010dfac_obj6, ((LocalView_p2r9g_b04_00_0010dfac_obj6 *) GT_LOAD_P(void, value->voidptr_fc))->ptr_0)->ptr_1c)(90.0f, (void *) GT_LOAD_P(void, value->voidptr_fc));
      GT_LOAD_FN(Vcall_0010dfac_1, GT_LOAD_P(Vtable_0010dfac_obj6, ((LocalView_p2r9g_b04_00_0010dfac_obj6 *) GT_LOAD_P(void, value->voidptr_fc))->ptr_0)->ptr_20)(270.0f, (void *) GT_LOAD_P(void, value->voidptr_fc));
    }
    FUN_0010df48(value2, (Arg0Object_7eae88 *) (value_bytes + 0x104), gen_str_0049da04);
    if (GT_LOAD_P(void, value->voidptr_104) != 0)
    {
      GT_LOAD_FN(Vcall_0010dfac_1, GT_LOAD_P(Vtable_0010dfac_obj7, ((LocalView_p2r9g_b04_00_0010dfac_obj7 *) GT_LOAD_P(void, value->voidptr_104))->ptr_0)->ptr_18)(0.31f, (void *) GT_LOAD_P(void, value->voidptr_104));
      GT_LOAD_FN(Vcall_0010dfac_1, GT_LOAD_P(Vtable_0010dfac_obj7, ((LocalView_p2r9g_b04_00_0010dfac_obj7 *) GT_LOAD_P(void, value->voidptr_104))->ptr_0)->ptr_1c)(135.0f, (void *) GT_LOAD_P(void, value->voidptr_104));
      GT_LOAD_FN(Vcall_0010dfac_1, GT_LOAD_P(Vtable_0010dfac_obj7, ((LocalView_p2r9g_b04_00_0010dfac_obj7 *) GT_LOAD_P(void, value->voidptr_104))->ptr_0)->ptr_20)(225.0f, (void *) GT_LOAD_P(void, value->voidptr_104));
    }
    FUN_0010dd88(value2, (Arg0Object_7eae88 *) (value_bytes + 0x10c));
    offset = 0;
    node_ptr = (LocalView_p2r9g_b04_00_0010dfac_tmp2 *) (value_bytes + 0x820);
    walk_ptr = (Arg0Object_7eae88 *) (value_bytes + 0x810);
    scan_ptr = ((Arg0Object_7eae88 *) ((void *) value + 0x800));
    cursor = ((Arg0Object_7eae88 *) ((void *) value + 0x830));
    object_ptr = (void *) value;
    do
    {
      object_ptr->u32_838 = 0;
      FUN_c561_0010dd88(value2, cursor);
      FUN_c561_0010dd88(value2, scan_ptr + 8);
      item_ptr = (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) (((u8 *) node_ptr) + (-0x18)))));
      offset = offset + 1;
      cursor = cursor + 0x40;
      scan_ptr = scan_ptr + 0x40;
      object_ptr = (void *) (((u8 *) object_ptr) + 0x40);
      if (item_ptr != 0)
      {
        GT_LOAD_FN(Vcall_0010dfac_7, GT_LOAD_P(Vtable_0010dfac_ptr, item_ptr->ptr_0)->ptr_18)(0.31f, item_ptr);
        GT_LOAD_FN(Vcall_0010dfac_1, GT_LOAD_P(Vtable_0010dfac_obj8, ((LocalView_p2r9g_b04_00_0010dfac_obj8 *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) (((u8 *) node_ptr) + (-0x18))))))->ptr_0)->ptr_1c)(45.0f, (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) (((u8 *) node_ptr) + (-0x18))))));
        GT_LOAD_FN(Vcall_0010dfac_1, GT_LOAD_P(Vtable_0010dfac_obj8, ((LocalView_p2r9g_b04_00_0010dfac_obj8 *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) (((u8 *) node_ptr) + (-0x18))))))->ptr_0)->ptr_20)(180.0f, (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) (((u8 *) node_ptr) + (-0x18))))));
        GT_LOAD_FN(Vcall_0010dfac_1, GT_LOAD_P(Vtable_0010dfac_obj8, ((LocalView_p2r9g_b04_00_0010dfac_obj8 *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) (((u8 *) node_ptr) + (-0x18))))))->ptr_0)->ptr_2c)(0.25f, (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) (((u8 *) node_ptr) + (-0x18))))));
      }
      FUN_c561_0010dd88(value2, walk_ptr + 8);
      walk_ptr = walk_ptr + 0x40;
      GT_LOAD_FN(Vcall_0010dfac_1, GT_LOAD_P(Vtable_0010dfac_obj9, ((LocalView_p2r9g_b04_00_0010dfac_obj9 *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) (((u8 *) node_ptr) + (-8))))))->ptr_0)->ptr_18)(0.31f, (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) (((u8 *) node_ptr) + (-8))))));
      GT_LOAD_FN(Vcall_0010dfac_1, GT_LOAD_P(Vtable_0010dfac_obj9, ((LocalView_p2r9g_b04_00_0010dfac_obj9 *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) (((u8 *) node_ptr) + (-8))))))->ptr_0)->ptr_1c)(45.0f, (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) (((u8 *) node_ptr) + (-8))))));
      GT_LOAD_FN(Vcall_0010dfac_1, GT_LOAD_P(Vtable_0010dfac_obj9, ((LocalView_p2r9g_b04_00_0010dfac_obj9 *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) (((u8 *) node_ptr) + (-8))))))->ptr_0)->ptr_20)(180.0f, (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) (((u8 *) node_ptr) + (-8))))));
      GT_LOAD_FN(Vcall_0010dfac_1, GT_LOAD_P(Vtable_0010dfac_obj9, ((LocalView_p2r9g_b04_00_0010dfac_obj9 *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) (((u8 *) node_ptr) + (-8))))))->ptr_0)->ptr_2c)(1.0f, (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) (((u8 *) node_ptr) + (-8))))));
      FUN_0010dd88(value2, ((u8 *) node_ptr) + 8);
      GT_LOAD_FN(Vcall_0010dfac_1, GT_LOAD_P(Vtable_0010dfac_obj10, ((LocalView_p2r9g_b04_00_0010dfac_obj10 *) GT_LOAD_P(void, node_ptr->voidptr_8))->ptr_0)->ptr_18)(0.31f, (void *) GT_LOAD_P(void, node_ptr->voidptr_8));
      GT_LOAD_FN(Vcall_0010dfac_1, GT_LOAD_P(Vtable_0010dfac_obj10, ((LocalView_p2r9g_b04_00_0010dfac_obj10 *) GT_LOAD_P(void, node_ptr->voidptr_8))->ptr_0)->ptr_1c)(90.0f, (void *) GT_LOAD_P(void, node_ptr->voidptr_8));
      GT_LOAD_FN(Vcall_0010dfac_1, GT_LOAD_P(Vtable_0010dfac_obj10, ((LocalView_p2r9g_b04_00_0010dfac_obj10 *) GT_LOAD_P(void, node_ptr->voidptr_8))->ptr_0)->ptr_20)(180.0f, (void *) GT_LOAD_P(void, node_ptr->voidptr_8));
      record_ptr = (void *) (((u8 *) node_ptr) + 8);
      node_ptr = (void *) (((u8 *) node_ptr) + 0x40);
      GT_LOAD_FN(Vcall_0010dfac_1, GT_LOAD_P(Vtable_0010dfac_obj11, ((LocalView_p2r9g_b04_00_0010dfac_obj11 *) GT_LOAD_P(void, record_ptr->voidptr_0))->ptr_0)->ptr_2c)(2.0f, (void *) GT_LOAD_P(void, record_ptr->voidptr_0));
    }
    while (offset != 4);
    value->u8_28 = 1;
    value->u8_1ac = 0;
    FUN_0033057c(value);
  }
  else
  {
    FUN_0033057c(value);
  }
  return;
}
