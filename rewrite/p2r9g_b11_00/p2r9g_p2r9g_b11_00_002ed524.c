/* GT PSP EBOOT 0x002ed524 - leaf helper */
#include "p2r9g_b11_00.h"
void *p2r9g_p2r9g_b11_00_002ed524(Arg0Object_51c7f7 *value, void *value2)
{
  Frame_002ed524 frame;
  u8 word;
  u8 data_word;
  u8 field_value;
  u32 result;
  LocalView_p2r9g_b11_00_002ed524_tmp2 *object_ptr;
  u32 raw_word;
  LocalView_p2r9g_b11_00_002ed524_ptr *item_ptr;
  LocalView_p2r9g_b11_00_002ed524_tmp4 *node_ptr;
  LocalView_p2r9g_b11_00_002ed524_tmp5 *record_ptr;
  u32 bits;
  LocalView_p2r9g_b11_00_002ed524_ptr2 *owner_ptr;
  u32 code_word;
  LocalView_p2r9g_b11_00_002ed524_ptr3 *target_ptr;
  void *aux_ptr;
  s32 state;
  result = FUN_002ee6e4(value2);
  frame.slot_40 = FUN_002ee93c(value2);
  frame.slot_3c = FUN_002ee954(value2);
  state = FUN_002ee834(value2);
  word = 0;
  if ((state != 0) && ((word = 1, GT_LOAD_P(LocalView_p2r9g_b11_00_002ed524_ptr3, value->ptr_4)->s8_311 == '\0')))
  {
    word = 0;
  }
  state = FUN_002ee840(value2);
  data_word = 0;
  if ((state != 0) && ((data_word = 1, GT_LOAD_P(LocalView_p2r9g_b11_00_002ed524_ptr3, value->ptr_4)->s8_312 == '\0')))
  {
    data_word = 0;
  }
  state = FUN_002ee840(value2);
  record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002ed524_ptr3, value->ptr_4);
  if (state == 0)
  {
    field_value = 0;
  }
  else
  {
    field_value = 1;
    if (record_ptr->s8_313 == '\0')
    {
      field_value = 0;
    }
  }
  target_ptr = (void *) (&value->ptr_4);
  if (((record_ptr->s8_311 != '\0') || (record_ptr->s8_312 != '\0')) || (record_ptr->s8_313 != '\0'))
  {
    if (word)
    {
      FUN_00354ad0(1, 1, 1, 1);
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002ed524_tmp2, target_ptr->ptr_0);
      FUN_003541f4(gt_fpu_from_bits(object_ptr->u32_314), gt_fpu_from_bits(object_ptr->u32_318), gt_fpu_from_bits(object_ptr->u32_31c), 0.0f);
    }
    if (data_word)
    {
      FUN_00354a74(1);
      FUN_003541bc(GenBitsF32((u32) 0x3f800000));
    }
    FUN_002ee864(value2);
    code_word = 2;
    bits = 4;
    if (!word)
    {
      code_word = 0;
    }
    if (!data_word)
    {
      bits = 0;
    }
    raw_word = 0x10;
    if (!field_value)
    {
      raw_word = 0;
    }
    FUN_00354218((raw_word | code_word) | bits);
  }
  FUN_00352a00(1);
  FUN_003529a0();
  FUN_00352a00(0);
  FUN_003529a0();
  item_ptr = (void *) FUN_002ed248(value);
  if (item_ptr != 0)
  {
    FUN_00352790(6, frame.slot_c0, 0, 0);
  }
  GT_LOAD_P(LocalView_p2r9g_b11_00_002ed524_tmp2, target_ptr->ptr_0)->u8_310 = 0;
  FUN_002ee828(value2, value);
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002ed524_tmp2, target_ptr->ptr_0);
  aux_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_298);
  record_ptr = 0;
  if (aux_ptr != 0)
  {
    while (1)
    {
      node_ptr = ((void *) object_ptr) + (((s32) ((__INTPTR_TYPE__) record_ptr)) * 0x14);
      record_ptr = (LocalView_p2r9g_b11_00_002ed524_tmp5 *)(((u8 *) record_ptr) + 1);
      if ((object_ptr->u32_2ac & node_ptr->u32_20) != 0)
      {
        FUN_002ee948(value2, node_ptr->u32_20);
        FUN_002ee960(value2, node_ptr->u32_24);
        if (item_ptr != 0)
        {
          if (node_ptr->s8_29 != '\0')
          {
            FUN_00352a00(1);
            GT_LOAD_FN(Vcall_002ed524_1, GT_LOAD_P(Vtable_002ed524_ptr, item_ptr->ptr_0)->ptr_8)(frame.slot_100, item_ptr);
            FUN_0034a734(frame.slot_80, frame.slot_100);
            FUN_003528dc(frame.slot_80);
            FUN_00352a00(0);
            GT_LOAD_FN(Vcall_002ed524_1, GT_LOAD_P(Vtable_002ed524_ptr, item_ptr->ptr_0)->ptr_c)(frame.slot_140, item_ptr);
            FUN_0034a734(frame.slot_80, frame.slot_140);
            FUN_003528dc(frame.slot_80);
          }
        }
        FUN_002ee864(value2);
        owner_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b11_00_002ed524_tmp2, target_ptr->ptr_0)->voidptr_2b4);
        if ((owner_ptr != 0) && (node_ptr->s8_28 != '\0'))
        {
          GT_LOAD_FN(Vcall_002ed524_1, GT_LOAD_P(Vtable_002ed524_ptr2, owner_ptr->ptr_0)->ptr_8)(owner_ptr, value2);
        }
        GT_LOAD_FN(Vcall_002ed524_1, GT_LOAD_P(Vtable_002ed524_obj1, ((LocalView_p2r9g_b11_00_002ed524_obj1 *) GT_LOAD_P(void, node_ptr->voidptr_18))->ptr_0)->ptr_8)(GT_LOAD_P(void, node_ptr->voidptr_18), value2);
        FUN_0034f80c();
      }
      if (aux_ptr == record_ptr)
        break;
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002ed524_tmp2, target_ptr->ptr_0);
    }

  }
  FUN_00352a00(1);
  FUN_00352940();
  FUN_00352a00(0);
  if (item_ptr != 0)
  {
    FUN_003528dc(frame.slot_c0);
  }
  FUN_00352940();
  FUN_56a5_002ee828(value2, result);
  FUN_002ee948(value2, frame.slot_40);
  return FUN_002ee960(value2, frame.slot_3c);
}
