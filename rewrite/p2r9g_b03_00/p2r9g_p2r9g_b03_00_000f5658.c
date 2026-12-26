/* GT PSP EBOOT 0x000f5658 - leaf helper */
#include "p2r9g_b03_00.h"
void p2r9g_p2r9g_b03_00_000f5658(Arg0Object_4d6647 *value, Arg1Object_339e38 *value2, Arg2Object_42cd78 *object3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8)
{
  Frame_000f5658 frame;
  u8 result;
  u32 offset;
  u32 delta;
  LocalView_p2r9g_b03_00_000f5658_ptr *object_ptr;
  s32 distance;
  LocalView_p2r9g_b03_00_000f5658_ptr2 *item_ptr;
  u32 word;
  s32 stride;
  u32 data_word;
  u32 field_value;
  u32 raw_word;
  u32 bits;
  u32 code_word;
  u32 token;
  LocalView_p2r9g_b03_00_000f5658_tmp12 *node_ptr;
  LocalView_p2r9g_b03_00_000f5658_tmp13 *record_ptr;
  LocalView_p2r9g_b03_00_000f5658_tmp14 *owner_ptr;
  LocalView_p2r9g_b03_00_000f5658_ptr3 *target_ptr;
  s32 call_result;
  node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000f5658_tmp14, value->ptr_8);
  if (node_ptr->s8_14 == '\0')
  {
    item_ptr = (void *) GT_LOAD_P(void, node_ptr->voidptr_10);
    if (item_ptr == 0)
    {
      node_ptr = (void *) GT_LOAD_P(Vtable_000f5658_object3, object3->ptr_0);
      goto label_1;
    }
    result = GT_LOAD_FN(Vcall_000f5658_1, GT_LOAD_P(Vtable_000f5658_ptr2, item_ptr->ptr_0)->ptr_8)(item_ptr, ((void *) node_ptr) + 4, object3, gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7, fvalue8);
    node_ptr->u8_14 = result;
  }
  node_ptr = (void *) GT_LOAD_P(Vtable_000f5658_object3, object3->ptr_0);
  label_1:
  owner_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b03_00_000f5658_tmp14, value->ptr_8);

  item_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_000f5658_3, GT_LOAD_P(Vtable_000f5658_object3, object3->ptr_0)->ptr_28)(object3));
  if (item_ptr != 0)
  {
    node_ptr = (void *) GT_LOAD_P(void, owner_ptr->voidptr_44);
    if (value2->s32_10 != 0)
    {
      FUN_00317eec((u8 *) owner_ptr + 0x40, value2->s32_10);
      call_result = owner_ptr->s32_44;
      node_ptr = (LocalView_p2r9g_b03_00_000f5658_tmp12 *) (((u8 *) (((void *) owner_ptr) + (((s32) ((__INTPTR_TYPE__) node_ptr)) * 0xc))) + 0x10);
      stride = node_ptr->s32_c;
      distance = node_ptr->s32_10;
      record_ptr = (LocalView_p2r9g_b03_00_000f5658_tmp13 *) (((u8 *) (((void *) owner_ptr) + (call_result * 0xc))) + 0x10);
      target_ptr = (void *) (&record_ptr->ptr_c);
      offset = GT_LOAD_FN(Vcall_000f5658_1, GT_LOAD_P(Vtable_000f5658_ptr2, item_ptr->ptr_0)->ptr_8)(item_ptr, 0, 0, 0, 0, 0, 0.0f, 0.0f);
      frame.slot_50 = 0;
      frame.slot_4c = 0;
      frame.slot_48 = 0;
      frame.slot_44 = 0;
      frame.slot_40 = 0;
      frame.slot_3c = 0;
      frame.slot_38 = 0;
      frame.slot_34 = 0;
      delta = (record_ptr->s32_10 - (s32) ((__UINTPTR_TYPE__) GT_LOAD_P(void, record_ptr->ptr_c))) >> 5;
      if (offset < delta)
      {
        FUN_003b66ac(target_ptr, (void *) (((u8 *) GT_LOAD_P(void, record_ptr->ptr_c)) + (offset * 0x20)), gt_ptr_from_u32(record_ptr->s32_10));
        target_ptr = (void *) GT_LOAD_P(void, target_ptr->voidptr_0);
      }
      else
      {
        fn_str_vector_m_fill_insert_003b7178(target_ptr, record_ptr->s32_10, offset - delta, &frame.slot_50);
        target_ptr = (void *) GT_LOAD_P(void, target_ptr->voidptr_0);
      }
      if (0 < ((s32) offset))
      {
        delta = 0;
        record_ptr = (void *) GT_LOAD_P(Vtable_000f5658_ptr2, item_ptr->ptr_0);
        while (1)
        {
          record_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_000f5658_2, GT_LOAD_P(Vtable_000f5658_ptr2, item_ptr->ptr_0)->ptr_c)(item_ptr, delta, frame.slot_60));
          if ((record_ptr == 0) && (((s32) delta) < ((distance - stride) >> 5)))
          {
            object_ptr = (void *) (((u8 *) GT_LOAD_P(void, node_ptr->voidptr_c)) + (delta * 0x20));
            token = object_ptr->u32_1c;
            word = object_ptr->u32_4;
            data_word = object_ptr->u32_8;
            field_value = object_ptr->u32_c;
            raw_word = object_ptr->u32_10;
            bits = object_ptr->u32_14;
            code_word = object_ptr->u32_18;
            target_ptr->u32_0 = object_ptr->u32_0;
            target_ptr->u32_4 = word;
            target_ptr->u32_8 = data_word;
            target_ptr->u32_c = field_value;
            target_ptr->u32_10 = raw_word;
            target_ptr->u32_14 = bits;
            target_ptr->u32_18 = code_word;
            target_ptr->u32_1c = token;
          }
          else
          {
            FUN_000fbff8(target_ptr, frame.slot_60);
          }
          delta = delta + 1;
          target_ptr = ((void *) target_ptr) + 0x20;
          if (offset == delta)
            break;
          record_ptr = (void *) GT_LOAD_P(Vtable_000f5658_ptr2, item_ptr->ptr_0);
        }

      }
      FUN_00318324((LocalView_p2r9g_b03_00_000f5658_tmp14 *) (((u8 *) owner_ptr) + 0x40), call_result);
    }
  }
  return;
}
