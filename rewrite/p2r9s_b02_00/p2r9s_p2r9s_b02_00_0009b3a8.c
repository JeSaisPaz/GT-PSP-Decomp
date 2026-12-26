/* GT PSP EBOOT 0x0009b3a8 - leaf helper */
#include "p2r9s_b02_00.h"
void p2r9s_p2r9s_b02_00_0009b3a8(Arg0Object_dd14f7 *value, Arg1Object_8e96cd *object2, u32 value3_word)
{
  u8 value3 = (u8) value3_word;
  Frame_0009b3a8 frame;
  u8 result;
  u16 call_result;
  u32 out_value;
  LocalView_p2r9s_b02_00_0009b3a8_tmp2 *object_ptr;
  void *aux_ptr;
  LocalView_p2r9s_b02_00_0009b3a8_ptr *item_ptr;
  u32 *temp_ptr;
  u32 word;
  u32 data_word;
  u32 field_value;
  LocalView_p2r9s_b02_00_0009b3a8_ptr *node_ptr;
  u32 *call_ptr;
  void *cursor;
  void *data_ptr;
  LocalView_p2r9s_b02_00_0009b3a8_tmp9 *record_ptr;
  void *work_ptr;
  u64 status_value;
  u16 op_result;
  s32 computed;
  FUN_000c9c48(value, object2);
  status_value = GT_LOAD_FN(Vcall_0009b3a8_1, GT_LOAD_P(Vtable_0009b3a8_object2, object2->ptr_0)->ptr_54)(object2);
  value->u64_50 = status_value;
  work_ptr = (void *) ((__INTPTR_TYPE__) gt_fpu_bits(GT_LOAD_FN(Vcall_0009b3a8_2_f, GT_LOAD_P(Vtable_0009b3a8_object2, object2->ptr_0)->ptr_58)(object2)));
  GT_STORE_P(value->ptr_58 , (void *) work_ptr);
  work_ptr = (void *) ((__INTPTR_TYPE__) gt_fpu_bits(GT_LOAD_FN(Vcall_0009b3a8_2_f, GT_LOAD_P(Vtable_0009b3a8_object2, object2->ptr_0)->ptr_5c)(object2)));
  GT_STORE_P(value->ptr_5c , (void *) work_ptr);
  work_ptr = (void *) ((__INTPTR_TYPE__) gt_fpu_bits(GT_LOAD_FN(Vcall_0009b3a8_2_f, GT_LOAD_P(Vtable_0009b3a8_object2, object2->ptr_0)->ptr_60)(object2)));
  GT_STORE_P(value->ptr_60 , (void *) work_ptr);
  work_ptr = (void *) ((__INTPTR_TYPE__) gt_fpu_bits(GT_LOAD_FN(Vcall_0009b3a8_2_f, GT_LOAD_P(Vtable_0009b3a8_object2, object2->ptr_0)->ptr_64)(object2)));
  GT_STORE_P(value->ptr_64 , (void *) work_ptr);
  work_ptr = (void *) ((__INTPTR_TYPE__) gt_fpu_bits(GT_LOAD_FN(Vcall_0009b3a8_2_f, GT_LOAD_P(Vtable_0009b3a8_object2, object2->ptr_0)->ptr_68)(object2)));
  GT_STORE_P(value->ptr_68 , (void *) work_ptr);
  work_ptr = (void *) ((__INTPTR_TYPE__) gt_fpu_bits(GT_LOAD_FN(Vcall_0009b3a8_2_f, GT_LOAD_P(Vtable_0009b3a8_object2, object2->ptr_0)->ptr_6c)(object2)));
  GT_STORE_P(value->ptr_6c , (void *) work_ptr);
  work_ptr = (void *) ((__INTPTR_TYPE__) gt_fpu_bits(GT_LOAD_FN(Vcall_0009b3a8_2_f, GT_LOAD_P(Vtable_0009b3a8_object2, object2->ptr_0)->ptr_70)(object2)));
  GT_STORE_P(value->ptr_70 , (void *) work_ptr);
  work_ptr = (void *) ((__INTPTR_TYPE__) gt_fpu_bits(GT_LOAD_FN(Vcall_0009b3a8_2_f, GT_LOAD_P(Vtable_0009b3a8_object2, object2->ptr_0)->ptr_7c)(object2)));
  GT_STORE_P(value->ptr_74 , (void *) work_ptr);
  work_ptr = (void *) ((__INTPTR_TYPE__) gt_fpu_bits(GT_LOAD_FN(Vcall_0009b3a8_2_f, GT_LOAD_P(Vtable_0009b3a8_object2, object2->ptr_0)->ptr_90)(object2)));
  GT_STORE_P(value->ptr_78 , (void *) work_ptr);
  work_ptr = (void *) ((__INTPTR_TYPE__) gt_fpu_bits(GT_LOAD_FN(Vcall_0009b3a8_2_f, GT_LOAD_P(Vtable_0009b3a8_object2, object2->ptr_0)->ptr_e0)(object2)));
  GT_STORE_P(value->ptr_7c , (void *) work_ptr);
  work_ptr = (void *) ((__INTPTR_TYPE__) gt_fpu_bits(GT_LOAD_FN(Vcall_0009b3a8_2_f, GT_LOAD_P(Vtable_0009b3a8_object2, object2->ptr_0)->ptr_e4)(object2)));
  GT_STORE_P(value->ptr_80 , (void *) work_ptr);
  work_ptr = (void *) ((__INTPTR_TYPE__) gt_fpu_bits(GT_LOAD_FN(Vcall_0009b3a8_2_f, GT_LOAD_P(Vtable_0009b3a8_object2, object2->ptr_0)->ptr_e8)(object2)));
  GT_STORE_P(value->ptr_84 , (void *) work_ptr);
  work_ptr = (void *) ((__INTPTR_TYPE__) gt_fpu_bits(GT_LOAD_FN(Vcall_0009b3a8_2_f, GT_LOAD_P(Vtable_0009b3a8_object2, object2->ptr_0)->ptr_ec)(object2)));
  GT_STORE_P(value->ptr_88 , (void *) work_ptr);
  call_result = GT_LOAD_FN(Vcall_0009b3a8_3, GT_LOAD_P(Vtable_0009b3a8_object2, object2->ptr_0)->ptr_80)(object2);
  value->u16_ab4 = call_result;
  op_result = GT_LOAD_FN(Vcall_0009b3a8_3, GT_LOAD_P(Vtable_0009b3a8_object2, object2->ptr_0)->ptr_84)(object2);
  value->u16_ab6 = op_result;
  out_value = GT_LOAD_FN(Vcall_0009b3a8_6, GT_LOAD_P(Vtable_0009b3a8_object2, object2->ptr_0)->ptr_98)(object2, 0);
  value->u32_ab8 = (value->u32_ab8 & 0xfffffc00) | (out_value & 0x3ff);
  out_value = GT_LOAD_FN(Vcall_0009b3a8_2, GT_LOAD_P(Vtable_0009b3a8_object2, object2->ptr_0)->ptr_94)(object2, gt_ptr_from_u32(*((u32 *) (((void *) object2) + 0x0))));
  value->u32_ab8 = (value->u32_ab8 & 0xfdffffff) | ((out_value & 1) << 0x19);
  out_value = GT_LOAD_FN(Vcall_0009b3a8_2, GT_LOAD_P(Vtable_0009b3a8_object2, object2->ptr_0)->ptr_b4)(object2, gt_ptr_from_u32(*((u32 *) (((void *) object2) + 0x0))));
  value->u32_ab8 = (value->u32_ab8 & 0xffffc3ff) | ((out_value & 0xf) << 10);
  out_value = GT_LOAD_FN(Vcall_0009b3a8_2, GT_LOAD_P(Vtable_0009b3a8_object2, object2->ptr_0)->ptr_b8)(object2, gt_ptr_from_u32(*((u32 *) (((void *) object2) + 0x0))));
  value->u32_ab8 = (value->u32_ab8 & 0xffe03fff) | ((out_value & 0x7f) << 0xe);
  out_value = GT_LOAD_FN(Vcall_0009b3a8_2, GT_LOAD_P(Vtable_0009b3a8_object2, object2->ptr_0)->ptr_bc)(object2, gt_ptr_from_u32(*((u32 *) (((void *) object2) + 0x0))));
  value->u32_ab8 = (value->u32_ab8 & 0xfe1fffff) | ((out_value & 0xf) << 0x15);
  out_value = GT_LOAD_FN(Vcall_0009b3a8_2, GT_LOAD_P(Vtable_0009b3a8_object2, object2->ptr_0)->ptr_c0)(object2, gt_ptr_from_u32(*((u32 *) (((void *) object2) + 0x0))));
  value->u32_ab8 = (value->u32_ab8 & 0xfbffffff) | ((out_value & 1) << 0x1a);
  out_value = GT_LOAD_FN(Vcall_0009b3a8_2, GT_LOAD_P(Vtable_0009b3a8_object2, object2->ptr_0)->ptr_c4)(object2, gt_ptr_from_u32(*((u32 *) (((void *) object2) + 0x0))));
  value->u32_ab8 = (value->u32_ab8 & 0xf7ffffff) | ((out_value & 1) << 0x1b);
  out_value = GT_LOAD_FN(Vcall_0009b3a8_2, GT_LOAD_P(Vtable_0009b3a8_object2, object2->ptr_0)->ptr_c8)(object2, gt_ptr_from_u32(*((u32 *) (((void *) object2) + 0x0))));
  value->u32_ab8 = (value->u32_ab8 & 0xefffffff) | ((out_value & 1) << 0x1c);
  out_value = GT_LOAD_FN(Vcall_0009b3a8_2, GT_LOAD_P(Vtable_0009b3a8_object2, object2->ptr_0)->ptr_cc)(object2, gt_ptr_from_u32(*((u32 *) (((void *) object2) + 0x0))));
  value->u32_ab8 = (value->u32_ab8 & 0xdfffffff) | ((out_value & 1) << 0x1d);
  out_value = GT_LOAD_FN(Vcall_0009b3a8_2, GT_LOAD_P(Vtable_0009b3a8_object2, object2->ptr_0)->ptr_d0)(object2, gt_ptr_from_u32(*((u32 *) (((void *) object2) + 0x0))));
  value->u32_ab8 = (value->u32_ab8 & 0xbfffffff) | ((out_value & 1) << 0x1e);
  computed = GT_LOAD_FN(Vcall_0009b3a8_4, GT_LOAD_P(Vtable_0009b3a8_object2, object2->ptr_0)->ptr_d4)(object2);
  value->u32_ab8 = (value->u32_ab8 & 0x7fffffff) | (computed << 0x1f);
  out_value = GT_LOAD_FN(Vcall_0009b3a8_2, GT_LOAD_P(Vtable_0009b3a8_object2, object2->ptr_0)->ptr_d8)(object2, 0);
  value->u32_abc = (value->u32_abc & 0xfffffffe) | (out_value & 1);
  out_value = GT_LOAD_FN(Vcall_0009b3a8_2, GT_LOAD_P(Vtable_0009b3a8_object2, object2->ptr_0)->ptr_dc)(object2, gt_ptr_from_u32(*((u32 *) (((void *) object2) + 0x0))));
  value->u32_abc = (value->u32_abc & 0xfffffffd) | ((out_value & 1) << 1);
  out_value = GT_LOAD_FN(Vcall_0009b3a8_2, GT_LOAD_P(Vtable_0009b3a8_object2, object2->ptr_0)->ptr_fc)(object2, 0);
  value->u32_abc = (value->u32_abc & 0xfffffffb) | ((out_value & 1) << 2);
  work_ptr = (void *) ((__INTPTR_TYPE__) gt_fpu_bits(GT_LOAD_FN(Vcall_0009b3a8_2_f, GT_LOAD_P(Vtable_0009b3a8_object2, object2->ptr_0)->ptr_f0)(object2)));
  GT_STORE_P(value->ptr_8c , (void *) work_ptr);
  GT_LOAD_FN(Vcall_0009b3a8_5, GT_LOAD_P(Vtable_0009b3a8_object2, object2->ptr_0)->ptr_2c)(object2, frame.slot_40, &frame.slot_34);
  value->f32_98 = GenBitsF32((u32) frame.slot_34);
  value->f32_94 = GenBitsF32((u32) frame.slot_2c);
  value->f32_90 = GenNegF(frame.slot_38);
  value->f32_9c = GenBitsF32((u32) frame.slot_30);
  frame.slot_44 = 4;
  frame.slot_48 = GT_LOAD_FN(Vcall_0009b3a8_2, GT_LOAD_P(Vtable_0009b3a8_object2, object2->ptr_0)->ptr_78)(object2, 0);
  temp_ptr = &frame.slot_48;
  if (((s32) frame.slot_44) <= ((s32) frame.slot_48))
  {
    temp_ptr = &frame.slot_44;
  }
  out_value = *temp_ptr;
  value->u32_abc = (value->u32_abc & 0xffffffc7) | ((out_value & 7) << 3);
  if ((out_value & 7) != 0)
  {
    object_ptr = (void *) value;
    cursor = 0;
    do
    {
      data_ptr = ((u8 *) cursor) + 1;
      work_ptr = (void *) ((__INTPTR_TYPE__) gt_fpu_bits(GT_LOAD_FN(Vcall_0009b3a8_6_f, GT_LOAD_P(Vtable_0009b3a8_object2, object2->ptr_0)->ptr_74)(object2, cursor)));
      GT_STORE_P(object_ptr->ptr_b8 , (void *) work_ptr);
      object_ptr = ((void *) object_ptr) + 4;
      cursor = data_ptr;
    }
    while (((s32) (((u32) ((__UINTPTR_TYPE__) data_ptr)))) < ((s32) (((u32) ((s32) ((value->u32_abc & 0x3f) >> 3))))));
  }
  frame.slot_4c = 4;
  frame.slot_50 = GT_LOAD_FN(Vcall_0009b3a8_2, GT_LOAD_P(Vtable_0009b3a8_object2, object2->ptr_0)->ptr_a0)(object2, 0);
  temp_ptr = &frame.slot_50;
  if (((s32) frame.slot_4c) <= ((s32) frame.slot_50))
  {
    temp_ptr = &frame.slot_4c;
  }
  out_value = *temp_ptr;
  value->u32_abc = (value->u32_abc & 0xfffffe3f) | ((out_value & 7) << 6);
  if ((out_value & 7) != 0)
  {
    object_ptr = (void *) value;
    cursor = 0;
    do
    {
      data_ptr = ((u8 *) cursor) + 1;
      work_ptr = (void *) ((__INTPTR_TYPE__) gt_fpu_bits(GT_LOAD_FN(Vcall_0009b3a8_6_f, GT_LOAD_P(Vtable_0009b3a8_object2, object2->ptr_0)->ptr_9c)(object2, cursor)));
      GT_STORE_P(object_ptr->ptr_c8 , (void *) work_ptr);
      object_ptr = ((void *) object_ptr) + 4;
      cursor = data_ptr;
    }
    while (((s32) (((u32) ((__UINTPTR_TYPE__) data_ptr)))) < ((s32) (((u32) ((s32) ((value->u32_abc & 0x1ff) >> 6))))));
  }
  frame.slot_54 = 4;
  frame.slot_58 = GT_LOAD_FN(Vcall_0009b3a8_2, GT_LOAD_P(Vtable_0009b3a8_object2, object2->ptr_0)->ptr_ac)(object2, 0);
  temp_ptr = &frame.slot_58;
  if (((s32) frame.slot_54) <= ((s32) frame.slot_58))
  {
    temp_ptr = &frame.slot_54;
  }
  out_value = *temp_ptr;
  value->u32_abc = (value->u32_abc & 0xffffe1ff) | ((out_value & 0xf) << 9);
  if ((out_value & 0xf) != 0)
  {
    cursor = ((void *) value) + 0x138;
    object_ptr = 0;
    do
    {
      data_ptr = ((void *) object_ptr) + 1;
      GT_LOAD_FN(Vcall_0009b3a8_5, GT_LOAD_P(Vtable_0009b3a8_object2, object2->ptr_0)->ptr_a8)(object2, cursor, object_ptr);
      cursor = ((u8 *) cursor) + 0x10;
      object_ptr = data_ptr;
    }
    while (((s32) (((u32) ((__UINTPTR_TYPE__) data_ptr)))) < ((s32) (((u32) ((s32) ((value->u32_abc & 0x1fff) >> 9))))));
  }
  frame.slot_5c = 4;
  frame.slot_60 = GT_LOAD_FN(Vcall_0009b3a8_2, GT_LOAD_P(Vtable_0009b3a8_object2, object2->ptr_0)->ptr_3c)(object2, 0);
  temp_ptr = &frame.slot_60;
  if (((s32) frame.slot_5c) <= ((s32) frame.slot_60))
  {
    temp_ptr = &frame.slot_5c;
  }
  out_value = *temp_ptr;
  value->u32_abc = (value->u32_abc & 0xffff1fff) | ((out_value & 7) << 0xd);
  if ((out_value & 7) != 0)
  {
    object_ptr = ((void *) value) + 0x178;
    cursor = ((void *) value) + 0x458;
    data_ptr = 0;
    record_ptr = (void *) value;
    do
    {
      aux_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_0009b3a8_6, GT_LOAD_P(Vtable_0009b3a8_object2, object2->ptr_0)->ptr_40)(object2, data_ptr));
      if (aux_ptr != 0)
      {
        FUN_000a44b0(object_ptr, aux_ptr);
      }
      aux_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_0009b3a8_6, GT_LOAD_P(Vtable_0009b3a8_object2, object2->ptr_0)->ptr_44)(object2, data_ptr));
      if (aux_ptr != 0)
      {
        FUN_000c9d7c(cursor, aux_ptr);
      }
      aux_ptr = ((u8 *) data_ptr) + 1;
      work_ptr = (void *) ((__INTPTR_TYPE__) gt_fpu_bits(GT_LOAD_FN(Vcall_0009b3a8_6_f, GT_LOAD_P(Vtable_0009b3a8_object2, object2->ptr_0)->ptr_a4)(object2, data_ptr)));
      GT_STORE_P(record_ptr->ptr_4e8 , (void *) work_ptr);
      record_ptr = (LocalView_p2r9s_b02_00_0009b3a8_tmp9 *) (((u8 *) record_ptr) + 4);
      object_ptr = (LocalView_p2r9s_b02_00_0009b3a8_tmp2 *) (((u8 *) object_ptr) + 0xb8);
      cursor = ((u8 *) cursor) + 0x24;
      data_ptr = aux_ptr;
    }
    while (((s32) (((u32) ((__UINTPTR_TYPE__) aux_ptr)))) < ((s32) (((u32) ((s32) ((value->u32_abc & 0xffff) >> 0xd))))));
  }
  frame.slot_64 = 0x20;
  frame.slot_68 = GT_LOAD_FN(Vcall_0009b3a8_2, GT_LOAD_P(Vtable_0009b3a8_object2, object2->ptr_0)->ptr_f4)(object2, 0);
  temp_ptr = &frame.slot_68;
  if (((s32) frame.slot_64) <= ((s32) frame.slot_68))
  {
    temp_ptr = &frame.slot_64;
  }
  out_value = *temp_ptr;
  value->u32_abc = (value->u32_abc & 0xffc0ffff) | ((out_value & 0x3f) << 0x10);
  if ((out_value & 0x3f) != 0)
  {
    cursor = 0;
    object_ptr = (LocalView_p2r9s_b02_00_0009b3a8_tmp2 *) (((u8 *) value) + 0x4f0);
    do
    {
      result = GT_LOAD_FN(Vcall_0009b3a8_7, GT_LOAD_P(Vtable_0009b3a8_object2, object2->ptr_0)->ptr_f8)(object2, cursor, (LocalView_p2r9s_b02_00_0009b3a8_tmp2 *) (((u8 *) object_ptr) + 8), (LocalView_p2r9s_b02_00_0009b3a8_tmp2 *) (((u8 *) object_ptr) + 0x18));
      object_ptr->u8_24 = result;
      cursor = ((u8 *) cursor) + 1;
      object_ptr = (LocalView_p2r9s_b02_00_0009b3a8_tmp2 *) (((u8 *) object_ptr) + 0x20);
    }
    while (((s32) (((u32) ((__UINTPTR_TYPE__) cursor)))) < ((s32) (((u32) ((s32) (value->u16_abe & 0x3f))))));
  }
  frame.slot_6c = 8;
  frame.slot_70 = ((u32 (*)(void *)) ((__INTPTR_TYPE__) (GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9s_b02_00_0009b3a8_ptr, object2->ptr_4)->voidptr_8))))(&object2->ptr_4);
  temp_ptr = &frame.slot_6c;
  if (((s32) frame.slot_70) < ((s32) frame.slot_6c))
  {
    temp_ptr = &frame.slot_70;
  }
  out_value = *temp_ptr;
  value->u32_abc = (value->u32_abc & 0xfc3fffff) | ((out_value & 0xf) << 0x16);
  if ((out_value & 0xf) != 0)
  {
    cursor = 0;
    object_ptr = (void *) value;
    do
    {
      item_ptr = (void *) ((__INTPTR_TYPE__) ((u32 (*)(void *, void *)) ((__INTPTR_TYPE__) (GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9s_b02_00_0009b3a8_ptr, object2->ptr_4)->voidptr_c))))(&object2->ptr_4, cursor));
      node_ptr = (void *) (((void *) object_ptr) + 0x8f8);
      call_ptr = (void *) (((u8 *) item_ptr) + 48);
      if (((((u32) ((__UINTPTR_TYPE__) item_ptr)) | ((u32) ((__UINTPTR_TYPE__) node_ptr))) & 3) == 0)
      {
        do
        {
          work_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_4);
          word = item_ptr->u32_8;
          data_word = item_ptr->u32_c;
          node_ptr->u32_0 = item_ptr->u32_0;
          item_ptr = ((void *) item_ptr) + 0x10;
          GT_STORE_P(node_ptr->ptr_4 , (void *) work_ptr);
          node_ptr->u32_8 = word;
          node_ptr->u32_c = data_word;
          node_ptr = ((void *) node_ptr) + 0x10;
        }
        while (((void *) item_ptr) != call_ptr);
        out_value = value->u32_abc;
      }
      else
      {
        do
        {
          work_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_0);
          word = item_ptr->u32_4;
          data_word = item_ptr->u32_8;
          field_value = item_ptr->u32_c;
          item_ptr = ((void *) item_ptr) + 0x10;
          GT_STORE_P(node_ptr->ptr_0 , (void *) work_ptr);
          node_ptr->u32_4 = word;
          node_ptr->u32_8 = data_word;
          node_ptr->u32_c = field_value;
          node_ptr = ((void *) node_ptr) + 0x10;
        }
        while (((void *) item_ptr) != call_ptr);
        out_value = value->u32_abc;
      }
      cursor = cursor + 1;
      object_ptr = ((void *) object_ptr) + 0x30;
    }
    while (((s32) (((u32) ((__UINTPTR_TYPE__) cursor)))) < ((s32) (((u32) ((s32) ((out_value & 0x3ffffff) >> 0x16))))));
  }
  result = GT_LOAD_FN(Vcall_0009b3a8_8, GT_LOAD_P(Vtable_0009b3a8_object2, object2->ptr_0)->ptr_100)(object2, 0);
  value->u8_ac0 = result;
  GT_LOAD_FN(Vcall_0009b3a8_9, GT_LOAD_P(Vtable_0009b3a8_object2, object2->ptr_0)->ptr_8c)(object2, ((Arg0Object_dd14f7 *) ((void *) value + 0xa0)), 0);
  GT_LOAD_FN(Vcall_0009b3a8_9, GT_LOAD_P(Vtable_0009b3a8_object2, object2->ptr_0)->ptr_110)(object2, ((Arg0Object_dd14f7 *) ((void *) value + 0xa78)), gt_ptr_from_u32(*((u32 *) (((void *) object2) + 0x0))));
  if (value3 != '\0')
  {
    computed = GT_LOAD_FN(Vcall_0009b3a8_4, GT_LOAD_P(Vtable_0009b3a8_object2, object2->ptr_0)->ptr_108)(object2);
    value->u32_ac0 = (value->u32_ac0 & 0xff) | (computed << 8);
    result = GT_LOAD_FN(Vcall_0009b3a8_8, GT_LOAD_P(Vtable_0009b3a8_object2, object2->ptr_0)->ptr_10c)(object2, gt_ptr_from_u32(*((u32 *) (((void *) object2) + 0x0))));
    value->u8_ac4 = result;
    work_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_0009b3a8_2, GT_LOAD_P(Vtable_0009b3a8_object2, object2->ptr_0)->ptr_104)(object2, 0));
    FUN_00378830(((Arg0Object_dd14f7 *) ((void *) value + 0xac5)), work_ptr, 0x10);
  }
  return;
}
