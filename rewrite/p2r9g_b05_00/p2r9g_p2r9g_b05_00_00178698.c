/* GT PSP EBOOT 0x00178698 - leaf helper */
#include "p2r9g_b05_00.h"
#include "../include/gt_fpu.h"
u32 p2r9g_p2r9g_b05_00_00178698(Arg0Object_669a4c *value, u32 value2, u32 value3, void *value4)
{
  Frame_00178698 frame;
  u8 word;
  u32 result;
  u32 state;
  LocalView_p2r9g_b05_00_00178698_tmp3 *object_ptr;
  u32 status;
  LocalView_p2r9g_b05_00_00178698_ptr *item_ptr;
  u16 mode;
  s32 offset;
  u32 call_result;
  LocalView_p2r9g_b05_00_00178698_ptr2 *node_ptr;
  LocalView_p2r9g_b05_00_00178698_ptr3 *record_ptr;
  u32 flag;
  u32 out_value;
  GT_STORE_P(frame.slot_48 , (void *) value4);
  result = FUN_014b_00173270(value, value2);
  state = FUN_00173280(value, value2);
  state = result ^ state;
  object_ptr = (void *) FUN_001a6910(value3);
  if ((object_ptr == 0) || ((GT_LOAD_P(LocalView_p2r9g_b05_00_NestedView_00178698_1, frame.slot_48)->u32_138 & 0x80) == 0))
  {
    frame.slot_4c = FUN_00178134(value, value2, 0, value3);
  }
  else
  {
    FUN_00173b14(value, value2, &frame.slot_60, frame.slot_5c);
    FUN_fdbf_001a6a94(gt_fpu_from_bits(frame.slot_60), gt_fpu_from_bits(frame.slot_5c[0]), value3);
    if (state == 0)
    {
      frame.slot_4c = 0;
    }
    else
      if ((result & 0x900) == 0)
    {
      frame.slot_4c = 0;
    }
    else
    {
      object_ptr = (LocalView_p2r9g_b05_00_00178698_tmp3 *) (((u8 *) GT_LOAD_P(void, value->voidptr_178)) + 1);
      GT_STORE_P(value->ptr_178 , (void *) ((void *) object_ptr));
      if (object_ptr == ((void *) ((__INTPTR_TYPE__) 4)))
      {
        frame.slot_4c = 0;
        value->u32_178 = 0;
      }
      else
      {
        frame.slot_4c = 0;
      }
    }
  }
  FUN_001a695c(value3, &frame.slot_68, &frame.slot_64);
  if (state == 0)
  {
    object_ptr = (void *) FUN_0017356c(value, value2);
    call_result = frame.slot_4c;
    if (object_ptr != 0)
    {
      object_ptr = (LocalView_p2r9g_b05_00_00178698_tmp3 *) ((__INTPTR_TYPE__) 8);
      if ((GT_LOAD_P(LocalView_p2r9g_b05_00_NestedView_00178698_1, frame.slot_48)->u32_138 & 0x20) == 0)
      {
        object_ptr = (LocalView_p2r9g_b05_00_00178698_tmp3 *) ((__INTPTR_TYPE__) 4);
      }
      offset = 0;
      if (gen_data_004da83c != (result & 0xf))
      {
        node_ptr = (void *) gen_arru32_004da844;
        do
        {
          offset = offset + 1;
          if (((u32) ((__UINTPTR_TYPE__) object_ptr)) == ((u32) offset))
            goto label_1;
          state = node_ptr->u32_0;
          node_ptr = ((void *) node_ptr) + 8;
        }
        while ((result & 0xf) != state);
      }
      call_result = ((u32 *) gen_arru8_004da840)[offset * 2];
      item_ptr = (void *) FUN_00257c20(0x40, 4);
      FUN_001d2378(gt_fpu_from_bits(frame.slot_68), gt_fpu_from_bits(frame.slot_64), item_ptr, value3, GT_LOAD_P(LocalView_p2r9g_b05_00_NestedView_00178698_1, frame.slot_48), call_result, value2 | 0x10, 0);
      GT_STORE_P(item_ptr->ptr_0 , (void *) gen_tbl_004c5758);
      item_ptr->u8_3c = 1;
      GT_STORE_P(frame.slot_a0 , (void *) item_ptr);
      thunk_FUN_32e0_00257ab8(frame.slot_84, &frame.slot_a0);
      FUN_0017383c(value, frame.slot_84);
      FUN_002579ec(frame.slot_84);
      call_result = 1;
    }
    goto label_1;
  }
  object_ptr = (void *) FUN_001a6544(value3);
  if (object_ptr == 0)
  {
    FUN_001a65a0(value3);
  }
  flag = state & (~result);
  status = FUN_001735b8(value, value2);
  frame.slot_50 = result & state;
  if (status == 0)
  {
    FUN_00173390(value, value2);
  }
  FUN_001735c8(value, value2, 0);
  if ((frame.slot_50 & 0xf) != 0)
  {
    if ((result & 0x800000) == 0)
    {
      status = status | (frame.slot_50 & 0xf);
      if ((GT_LOAD_P(LocalView_p2r9g_b05_00_NestedView_00178698_1, frame.slot_48)->u32_138 & 0x20) != 0)
      {
        node_ptr = (void *) gen_arru32_004da85c;
        word = 0;
        state = gen_data_004da85c;
        while (1)
        {
          call_result = frame.slot_68;
          if (status == state)
          {
            state = node_ptr->u32_4;
            frame.slot_4c = 1;
            out_value = frame.slot_64;
            item_ptr = (void *) FUN_00257c20(0x40, 4);
            FUN_001d2378(gt_fpu_from_bits(call_result), gt_fpu_from_bits(out_value), item_ptr, value3, GT_LOAD_P(LocalView_p2r9g_b05_00_NestedView_00178698_1, frame.slot_48), state, value2 | 0x10, 0);
            GT_STORE_P(item_ptr->ptr_0 , (void *) gen_tbl_004c5758);
            item_ptr->u8_3c = 0;
            GT_STORE_P(frame.slot_8c , (void *) item_ptr);
            thunk_FUN_32e0_00257ab8(frame.slot_70, &frame.slot_8c);
            FUN_0017383c(value, frame.slot_70);
            FUN_002579ec(frame.slot_70);
            FUN_00173558(value, value2);
            word = 1;
          }
          node_ptr = ((void *) node_ptr) + 8;
          if (((void *) node_ptr) == (gen_arru32_004da83c + 0x10))
            break;
          state = node_ptr->u32_0;
        }

        if (word)
          goto label_2;
      }
      object_ptr = ((void *) value) + (value2 * 2);
      mode = object_ptr->s16_156 + 1;
      object_ptr->u16_156 = mode;
      if (mode < 3)
      {
        result = result & (~status);
        FUN_001735c8(value, value2, status);
      }
      else
      {
        node_ptr = (void *) gen_arru32_004da83c;
        state = gen_data_004da83c;
        while (1)
        {
          call_result = frame.slot_68;
          if ((status & state) != 0)
          {
            state = node_ptr->u32_4;
            frame.slot_4c = 1;
            out_value = frame.slot_64;
            item_ptr = (void *) FUN_00257c20(0x40, 4);
            FUN_001d2378(gt_fpu_from_bits(call_result), gt_fpu_from_bits(out_value), item_ptr, value3, GT_LOAD_P(LocalView_p2r9g_b05_00_NestedView_00178698_1, frame.slot_48), state, value2 | 0x10, 0);
            GT_STORE_P(item_ptr->ptr_0 , (void *) gen_tbl_004c5758);
            item_ptr->u8_3c = 0;
            GT_STORE_P(frame.slot_90 , (void *) item_ptr);
            thunk_FUN_32e0_00257ab8(frame.slot_74, &frame.slot_90);
            FUN_0017383c(value, frame.slot_74);
            FUN_002579ec(frame.slot_74);
            FUN_00173558(value, value2);
          }
          node_ptr = ((void *) node_ptr) + 8;
          if (((void *) node_ptr) == gen_arru32_004da85c)
            break;
          state = node_ptr->u32_0;
        }

      }
    }
    else
    {
      node_ptr = (void *) gen_arru32_004da83c;
      state = gen_data_004da83c;
      while (1)
      {
        call_result = frame.slot_68;
        if ((frame.slot_50 & state) != 0)
        {
          state = node_ptr->u32_4;
          frame.slot_4c = 1;
          out_value = frame.slot_64;
          item_ptr = (void *) FUN_00257c20(0x40, 4);
          FUN_001d2378(gt_fpu_from_bits(call_result), gt_fpu_from_bits(out_value), item_ptr, value3, GT_LOAD_P(LocalView_p2r9g_b05_00_NestedView_00178698_1, frame.slot_48), state, value2 | 0x10, 0);
          GT_STORE_P(item_ptr->ptr_0 , (void *) gen_tbl_004c5758);
          item_ptr->u8_3c = 0;
          GT_STORE_P(frame.slot_88 , (void *) item_ptr);
          thunk_FUN_32e0_00257ab8(frame.slot_6c, &frame.slot_88);
          FUN_0017383c(value, frame.slot_6c);
          FUN_002579ec(frame.slot_6c);
          FUN_00173558(value, value2);
        }
        node_ptr = ((void *) node_ptr) + 8;
        if (((void *) node_ptr) == gen_arru32_004da85c)
          break;
        state = node_ptr->u32_0;
      }

    }
  }
  label_2:
  if ((flag & 0xf) != 0)
  {
    node_ptr = (void *) gen_arru32_004da83c;
    state = gen_data_004da83c;
    while (1)
    {
      call_result = frame.slot_68;
      if ((flag & state) != 0)
      {
        state = node_ptr->u32_4;
        frame.slot_4c = 1;
        out_value = frame.slot_64;
        item_ptr = (void *) FUN_00257c20(0x3c, 4);
        FUN_001d2378(gt_fpu_from_bits(call_result), gt_fpu_from_bits(out_value), item_ptr, value3, GT_LOAD_P(LocalView_p2r9g_b05_00_NestedView_00178698_1, frame.slot_48), state, value2 | 0x10, 0);
        GT_STORE_P(item_ptr->ptr_0 , (void *) gen_tbl_004c5888);
        GT_STORE_P(frame.slot_94 , (void *) item_ptr);
        thunk_FUN_32e0_00257ab8(frame.slot_78, &frame.slot_94);
        FUN_0017383c(value, frame.slot_78);
        FUN_002579ec(frame.slot_78);
      }
      node_ptr = ((void *) node_ptr) + 8;
      if (((void *) node_ptr) == gen_arru32_004da85c)
        break;
      state = node_ptr->u32_0;
    }

  }

  if ((frame.slot_50 != 0) && (GT_LOAD_P(void, gen_ptr_004da7c0) != ((void *) ((__INTPTR_TYPE__) 0xffffff))))
  {
    record_ptr = (void *) gen_arrs32_004da7c8;
    object_ptr = GT_LOAD_P(void, gen_ptr_004da7c0);
    do
    {
      call_result = frame.slot_68;
      if (((value->u8_203 == '\0') || (value->u8_202 == '\0')) || (((u32 *) record_ptr)[-3] != 0x800))
      {
        if ((frame.slot_50 & ((u32 *) record_ptr)[-3]) == 0)
        {
          object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b05_00_00178698_tmp3, record_ptr->ptr_0);
        }
        else
        {
          out_value = frame.slot_64;
          item_ptr = (void *) FUN_00257c20(0x40, 4);
          FUN_bd4b_001d2378(gt_fpu_from_bits(call_result), gt_fpu_from_bits(out_value), item_ptr, value3, GT_LOAD_P(LocalView_p2r9g_b05_00_NestedView_00178698_1, frame.slot_48), object_ptr, value2 | 0x10, 0);
          GT_STORE_P(item_ptr->ptr_0 , (void *) gen_tbl_004c5758);
          item_ptr->u8_3c = 0;
          frame.slot_4c = 1;
          GT_STORE_P(frame.slot_98 , (void *) item_ptr);
          thunk_FUN_32e0_00257ab8(frame.slot_7c, &frame.slot_98);
          FUN_0017383c(value, frame.slot_7c);
          FUN_002579ec(frame.slot_7c);
          FUN_00173658(value, ((u32 *) record_ptr)[-2]);
          object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b05_00_00178698_tmp3, record_ptr->ptr_0);
        }
      }
      else
      {
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b05_00_00178698_tmp3, record_ptr->ptr_0);
      }
      record_ptr = (LocalView_p2r9g_b05_00_00178698_ptr3 *) (((u8 *) record_ptr) + 8);
    }
    while (object_ptr != ((void *) ((__INTPTR_TYPE__) 0xffffff)));
  }
  call_result = frame.slot_4c;
  if ((flag != 0) && (GT_LOAD_P(void, gen_ptr_004da7c0) != ((void *) ((__INTPTR_TYPE__) 0xffffff))))
  {
    record_ptr = (void *) gen_arrs32_004da7c8;
    object_ptr = GT_LOAD_P(void, gen_ptr_004da7c0);
    do
    {
      call_result = frame.slot_68;
      if (((value->u8_203 == '\0') || (value->u8_202 == '\0')) || (((u32 *) record_ptr)[-3] != 0x800))
      {
        if ((flag & ((u32 *) record_ptr)[-3]) == 0)
        {
          object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b05_00_00178698_tmp3, record_ptr->ptr_0);
        }
        else
        {
          out_value = frame.slot_64;
          item_ptr = (void *) FUN_00257c20(0x3c, 4);
          FUN_bd4b_001d2378(gt_fpu_from_bits(call_result), gt_fpu_from_bits(out_value), item_ptr, value3, GT_LOAD_P(LocalView_p2r9g_b05_00_NestedView_00178698_1, frame.slot_48), object_ptr, value2 | 0x10, 0);
          GT_STORE_P(item_ptr->ptr_0 , (void *) gen_tbl_004c5888);
          GT_STORE_P(frame.slot_9c , (void *) item_ptr);
          thunk_FUN_32e0_00257ab8(frame.slot_80, &frame.slot_9c);
          FUN_0017383c(value, frame.slot_80);
          frame.slot_4c = 1;
          FUN_002579ec(frame.slot_80);
          object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b05_00_00178698_tmp3, record_ptr->ptr_0);
        }
      }
      else
      {
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b05_00_00178698_tmp3, record_ptr->ptr_0);
      }
      record_ptr = (LocalView_p2r9g_b05_00_00178698_ptr3 *) (((u8 *) record_ptr) + 8);
      call_result = frame.slot_4c;
    }
    while (object_ptr != ((void *) ((__INTPTR_TYPE__) 0xffffff)));
  }
  label_1:
  FUN_00173358(value, value2, result);

  return call_result;
}
