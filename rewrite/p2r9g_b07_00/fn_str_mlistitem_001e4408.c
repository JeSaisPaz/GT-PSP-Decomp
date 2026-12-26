/* GT PSP EBOOT 0x001e4408 - leaf helper */
#include "p2r9g_b07_00.h"
void fn_str_mlistitem_001e4408(Arg0Object_8c2431 *value, s32 value2, s32 value3, s32 value4)
{
  Frame_001e4408 frame;
  GT_PTR32(u8) *aux_ptr;
  LocalView_p2r9g_b07_00_001e4408_tmp *object_ptr;
  void *temp_ptr;
  u32 offset;
  LocalView_p2r9g_b07_00_001e4408_ptr2 *item_ptr;
  LocalView_p2r9g_b07_00_001e4408_ptr3 *node_ptr;
  u8 *cursor;
  u32 delta;
  LocalView_p2r9g_b07_00_001e4408_ptr4 *record_ptr;
  void *scan_ptr;
  void *call_ptr;
  delta = value3 * value4;
  object_ptr = (LocalView_p2r9g_b07_00_001e4408_tmp *) (((u8 *) (((void *) value) + (value->s32_180 * 0xc))) + 0x160);
  GT_STORE_P(frame.slot_4c , (void *) (&object_ptr->s32_8));
  frame.slot_50 = (object_ptr->s32_c - object_ptr->s32_8) >> 2;
  if (delta != frame.slot_50)
  {
    frame.slot_48 = value3;
    frame.slot_44 = value4;
    FUN_003304e0(gen_arru8_004f1734);
    object_ptr = (void *) GT_LOAD_P(void, value->voidptr_180);
    call_ptr = (void *) FUN_00257c20(0x24, 4);
    object_ptr = (LocalView_p2r9g_b07_00_001e4408_tmp *) (((u8 *) (((void *) value) + ((((u8 *) ((__INTPTR_TYPE__) 1)) - ((u8 *) object_ptr)) * 0xc))) + 0x160);
    record_ptr = (void *) (&object_ptr->s32_8);
    FUN_00216720(call_ptr);
    frame.slot_88 = (u32) ((__UINTPTR_TYPE__) call_ptr);
    FUN_00257ab8(frame.slot_84, &frame.slot_88);
    offset = (object_ptr->s32_c - object_ptr->s32_8) >> 2;
    if (delta < offset)
    {
      GT_STORE_P(frame.slot_40 , (void *) ((__INTPTR_TYPE__) (delta * 4)));
      FUN_003fe8f0(record_ptr, ((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(void, object_ptr->voidptr_8))) + GT_LOAD_P(void, frame.slot_40), object_ptr->s32_c);
    }
    else
    {
      fn_str_vector_m_fill_insert_003fea4c(record_ptr, object_ptr->s32_c, delta - offset, frame.slot_84);
      GT_STORE_P(frame.slot_40 , (void *) ((__INTPTR_TYPE__) (delta * 4)));
    }
    FUN_002579ec(frame.slot_84);
    if (0 < ((s32) delta))
    {
      offset = 0;
      object_ptr = 0;
      do
      {
        if (((s32) offset) < ((s32) frame.slot_50))
        {
          if (((u32 *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) object_ptr) + (u32) (__UINTPTR_TYPE__) (GT_LOAD_P(void, record_ptr->voidptr_0)))))) != (((void *) object_ptr) + GT_LOAD_P(LocalView_p2r9g_b07_00_NestedView_001e4408_1, frame.slot_4c)->u32_0))
          {
            FUN_8cdc_00257ad8((u32 *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) object_ptr) + (u32) (__UINTPTR_TYPE__) (GT_LOAD_P(void, record_ptr->voidptr_0))))), *((u32 *) (((void *) object_ptr) + GT_LOAD_P(LocalView_p2r9g_b07_00_NestedView_001e4408_1, frame.slot_4c)->u32_0)));
          }
        }
        else
        {
          cursor = (void *) GT_LOAD_P(void, record_ptr->voidptr_0);
          call_ptr = (void *) FUN_00257c20(0x24, 4);
          FUN_00216720(call_ptr);
          frame.slot_8c = (u32) ((__UINTPTR_TYPE__) call_ptr);
          FUN_00257ab8(&frame.slot_7c, &frame.slot_8c);
          if (((void *) (((u32) ((__UINTPTR_TYPE__) object_ptr)) + cursor)) != (&frame.slot_7c))
          {
            FUN_70d5_00257ad8(((u32) ((__UINTPTR_TYPE__) object_ptr)) + cursor, frame.slot_7c);
          }
          FUN_002579ec(&frame.slot_7c);
        }
        offset = offset + 1;
        object_ptr = (LocalView_p2r9g_b07_00_001e4408_tmp *) (((u8 *) object_ptr) + 4);
      }
      while (delta != offset);
    }
    FUN_003304e0(gen_arru8_004f175c);
    value->s32_180 = 1 - value->s32_180;
    FUN_001e3c4c(value, value->u32_19c);
    value->u32_1a8 = 0xffffffff;
    if (value2 != 0)
    {
      GT_STORE_P(frame.slot_70 , (void *) gen_tbl_004cbd88);
      frame.slot_58 = 0;
      frame.slot_68 = 0;
      frame.slot_64 = 0;
      GT_STORE_P(frame.slot_60 , (void *) (&frame.slot_68));
      GT_STORE_P(frame.slot_5c , (void *) (&frame.slot_68));
      frame.slot_90 = FUN_001b5e60();
      item_ptr = (void *) FUN_003f5104(frame.slot_6c, &frame.slot_90);
      if ((((void *) item_ptr) == (&frame.slot_68)) || (frame.slot_90 < ((u32) item_ptr->u32_10)))
      {
        frame.slot_78[0] = frame.slot_90;
        frame.slot_78[1] = 0;
        item_ptr = (void *) FUN_003f59bc(frame.slot_6c, item_ptr, frame.slot_78);
      }
      node_ptr = (void *) FUN_0035e344(0xc);
      GT_STORE_P(node_ptr->ptr_0 , (void *) gen_tbl_004cb8f8);
      GT_STORE_P(node_ptr->ptr_4 , (void *) gen_code_004056b0);
      node_ptr->u32_8 = 0;
      GT_STORE_P(item_ptr->ptr_14 , (void *) node_ptr);
      GT_STORE_P(frame.slot_70 , (void *) gen_tbl_004cb8e8);
      GT_STORE_P(frame.slot_54 , (void *) value);
      FUN_001a5314(gt_ptr_from_u32((u32)value2), gt_u32_from_ptr((u32 *) (((u8 *) frame.slot_78) + 8)));
      GT_STORE_P(frame.slot_70 , (void *) gen_tbl_004cb8e8);
      FUN_001f982c((u32 *) (((u8 *) frame.slot_78) + 8));
    }
    scan_ptr = (void *) GT_LOAD_P(void, frame.slot_40);
    value->s32_154 = frame.slot_48;
    value->s32_158 = frame.slot_44;
    FUN_0033057c(gen_arru8_004f175c);
    FUN_0031847c();
    value = (Arg0Object_8c2431 *) (((u8 *) value) + ((1 - value->s32_180) * 0xc));
    record_ptr = (void *) (((u8 *) value) + 0x168);
    for (; cursor = (void *) GT_LOAD_P(void, record_ptr->voidptr_0), delta < ((u32) ((((u8 *) GT_LOAD_P(void, value->voidptr_16c)) - cursor) >> 2)); delta = delta + 1)
    {
      cursor = GT_LOAD_P(void, *((GT_PTR32(void) *) (((u32) ((__UINTPTR_TYPE__) scan_ptr)) + cursor)));
      if (cursor == 0)
      {
        FUN_70d5_00257b7c(gen_str_004a3a64, 0xc);
      }
      thunk_FUN_00257a78(frame.slot_78 + 2, cursor + 0xc);
      cursor = GT_LOAD_P(void, *((GT_PTR32(void) *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) scan_ptr) + (u32) (__UINTPTR_TYPE__) (GT_LOAD_P(void, record_ptr->voidptr_0)))))));
      if (cursor == 0)
      {
        FUN_00257b7c(gen_str_004a3a64);
      }
      item_ptr = (void *) (cursor + 0xc);
      thunk_FUN_236e_00257ab8(&frame.slot_80, gen_arrs32_004f2ed8);
      if (((void *) item_ptr) != (&frame.slot_80))
      {
        FUN_70d5_00257ad8(item_ptr, frame.slot_80);
      }
      FUN_002579ec(&frame.slot_80);
      if (GT_LOAD_P(GT_PTR32(u8), frame.slot_70) != 0)
      {
        if (value2 != 0)
        {
          FUN_8cdc_001b64d8(GT_LOAD_P(GT_PTR32(u8), frame.slot_70), value2);
        }
        aux_ptr = (void *) GT_LOAD_P(GT_PTR32(u8), frame.slot_70);
        if (GT_LOAD_P(GT_PTR32(u8), frame.slot_70) == 0)
        {
          FUN_00257b7c(gen_str_004a3a08);
        }
        FUN_001b66cc(aux_ptr, 0);
      }
      FUN_002579ec(frame.slot_78 + 2);
      scan_ptr = scan_ptr + 4;
    }

    FUN_0033057c(gen_arru8_004f1734);
  }
  return;
}
