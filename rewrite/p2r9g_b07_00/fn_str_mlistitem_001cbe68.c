/* GT PSP EBOOT 0x001cbe68 - leaf helper */
#include "p2r9g_b07_00.h"
void fn_str_mlistitem_001cbe68(Arg0Object_e5807a *value, s32 value2, u32 value3)
{
  Frame_001cbe68 frame;
  GT_PTR32(u8) *aux_ptr;
  void *temp_ptr;
  u32 offset;
  LocalView_p2r9g_b07_00_001cbe68_ptr2 *object_ptr;
  LocalView_p2r9g_b07_00_001cbe68_ptr3 *item_ptr;
  u8 *cursor;
  void *scan_ptr;
  LocalView_p2r9g_b07_00_001cbe68_ptr5 *node_ptr;
  LocalView_p2r9g_b07_00_001cbe68_ptr5 *record_ptr;
  void *call_ptr;
  record_ptr = (void *) (((u8 *) (((void *) value) + (value->s32_178 * 0xc))) + 0x160);
  frame.slot_40 = (record_ptr->s32_4 - record_ptr->s32_0) >> 2;
  if (frame.slot_40 != value3)
  {
    frame.slot_3c = value2;
    FUN_003304e0(gen_arru8_004f110c);
    node_ptr = (void *) (((u8 *) (((void *) value) + ((1 - value->s32_178) * 0xc))) + 0x160);
    call_ptr = (void *) FUN_00257c20(0x24, 4);
    FUN_00216720(call_ptr);
    frame.slot_78 = (u32) ((__UINTPTR_TYPE__) call_ptr);
    FUN_00257ab8(frame.slot_74, &frame.slot_78);
    offset = (node_ptr->s32_4 - node_ptr->s32_0) >> 2;
    if (value3 < offset)
    {
      GT_STORE_P(frame.slot_38 , (void *) ((__INTPTR_TYPE__) (value3 * 4)));
      FUN_003fe8f0(node_ptr, ((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(void, node_ptr->voidptr_0))) + GT_LOAD_P(void, frame.slot_38), node_ptr->s32_4);
    }
    else
    {
      fn_str_vector_m_fill_insert_003fea4c(node_ptr, node_ptr->s32_4, value3 - offset, frame.slot_74);
      GT_STORE_P(frame.slot_38 , (void *) ((__INTPTR_TYPE__) (value3 << 2)));
    }
    FUN_002579ec(frame.slot_74);
    if (0 < ((s32) value3))
    {
      offset = 0;
      scan_ptr = 0;
      do
      {
        if (((s32) offset) < ((s32) frame.slot_40))
        {
          if ((((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(void, node_ptr->voidptr_0))) + scan_ptr) != (((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(void, record_ptr->voidptr_0))) + scan_ptr))
          {
            FUN_8cdc_00257ad8(((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(void, node_ptr->voidptr_0))) + scan_ptr, *((u32 *) (((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(void, record_ptr->voidptr_0))) + scan_ptr)));
          }
        }
        else
        {
          cursor = (void *) GT_LOAD_P(void, node_ptr->voidptr_0);
          call_ptr = (void *) FUN_00257c20(0x24, 4);
          FUN_00216720(call_ptr);
          frame.slot_7c = (u32) ((__UINTPTR_TYPE__) call_ptr);
          FUN_00257ab8(&frame.slot_6c, &frame.slot_7c);
          if (((u32 *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) scan_ptr) + (u32) (__UINTPTR_TYPE__) cursor)))) != (&frame.slot_6c))
          {
            FUN_70d5_00257ad8((u32 *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) scan_ptr) + (u32) (__UINTPTR_TYPE__) cursor))), frame.slot_6c);
          }
          FUN_002579ec(&frame.slot_6c);
        }
        offset = offset + 1;
        scan_ptr = scan_ptr + 4;
      }
      while (value3 != offset);
    }
    FUN_003304e0(gen_arru8_004f1134);
    value->s32_178 = 1 - value->s32_178;
    FUN_001ca914(value, value->u32_198);
    value->u32_1a4 = 0xffffffff;
    if (frame.slot_3c != 0)
    {
      GT_STORE_P(frame.slot_60 , (void *) gen_tbl_004cbd88);
      frame.slot_48 = 0;
      frame.slot_58 = 0;
      frame.slot_54 = 0;
      GT_STORE_P(frame.slot_50 , (void *) (&frame.slot_58));
      GT_STORE_P(frame.slot_4c , (void *) (&frame.slot_58));
      frame.slot_80 = FUN_001b5e60();
      object_ptr = (void *) FUN_003f5104(frame.slot_5c, &frame.slot_80);
      if ((((void *) object_ptr) == (&frame.slot_58)) || (frame.slot_80 < ((u32) object_ptr->u32_10)))
      {
        frame.slot_68[0] = frame.slot_80;
        frame.slot_68[1] = 0;
        object_ptr = (void *) FUN_003f59bc(frame.slot_5c, object_ptr, frame.slot_68);
      }
      item_ptr = (void *) FUN_0035e344(0xc);
      GT_STORE_P(item_ptr->ptr_0 , (void *) gen_tbl_004cb278);
      GT_STORE_P(item_ptr->ptr_4 , (void *) gen_code_003fe440);
      item_ptr->u32_8 = 0;
      GT_STORE_P(object_ptr->ptr_14 , (void *) item_ptr);
      GT_STORE_P(frame.slot_60 , (void *) gen_tbl_004cb268);
      GT_STORE_P(frame.slot_44 , (void *) value);
      FUN_001a5314(gt_ptr_from_u32((u32)frame.slot_3c), gt_u32_from_ptr((u32 *) (((u8 *) frame.slot_68) + 8)));
      GT_STORE_P(frame.slot_60 , (void *) gen_tbl_004cb268);
      FUN_001f982c((u32 *) (((u8 *) frame.slot_68) + 8));
    }
    FUN_0033057c(gen_arru8_004f1134);
    FUN_0031847c();
    record_ptr = (void *) (((u8 *) (((void *) value) + ((1 - value->s32_178) * 0xc))) + 0x160);
    scan_ptr = (void *) GT_LOAD_P(void, frame.slot_38);
    for (; value3 < ((u32) ((record_ptr->s32_4 - record_ptr->s32_0) >> 2)); value3 = value3 + 1)
    {
      cursor = GT_LOAD_P(void, *((GT_PTR32(void) *) (((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(void, record_ptr->voidptr_0))) + scan_ptr)));
      if (cursor == 0)
      {
        FUN_70d5_00257b7c(gen_str_004a29dc, 0xc);
      }
      thunk_FUN_00257a78((u32 *) (((u8 *) frame.slot_68) + 8), cursor + 0xc);
      cursor = GT_LOAD_P(void, *((GT_PTR32(void) *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) scan_ptr) + (u32) (__UINTPTR_TYPE__) (GT_LOAD_P(void, record_ptr->voidptr_0)))))));
      if (cursor == 0)
      {
        FUN_00257b7c(gen_str_004a29dc);
      }
      object_ptr = (void *) (cursor + 0xc);
      thunk_FUN_236e_00257ab8(&frame.slot_70, gen_arrs32_004f2ed8);
      if (((void *) object_ptr) != (&frame.slot_70))
      {
        FUN_70d5_00257ad8(object_ptr, frame.slot_70);
      }
      FUN_002579ec(&frame.slot_70);
      if (GT_LOAD_P(GT_PTR32(u8), frame.slot_60) != 0)
      {
        if (frame.slot_3c != 0)
        {
          FUN_001b64d8(GT_LOAD_P(GT_PTR32(u8), frame.slot_60), frame.slot_3c);
        }
        aux_ptr = (void *) GT_LOAD_P(GT_PTR32(u8), frame.slot_60);
        if (GT_LOAD_P(GT_PTR32(u8), frame.slot_60) == 0)
        {
          FUN_00257b7c(gen_str_004a2984);
        }
        FUN_001b66cc(aux_ptr, 0);
      }
      FUN_002579ec(frame.slot_68 + 2);
      scan_ptr = scan_ptr + 4;
    }

    FUN_0033057c(gen_arru8_004f110c);
  }
  return;
}
