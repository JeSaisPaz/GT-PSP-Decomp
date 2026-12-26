/* GT PSP EBOOT 0x001add10 - leaf helper */
#include "p2r9g_b06_00.h"
void fn_str_mrendercontext_001add10(u32 value, u32 value2, void *value3, Arg3Object_29697d *value4)
{
  Frame_001add10 frame;
  void *cursor;
  s32 offset;
  void *aux_ptr;
  LocalView_p2r9g_b06_00_001add10_ptr *object_ptr;
  void *call_ptr;
  u32 *data_ptr;
  void *scan_ptr;
  LocalView_p2r9g_b06_00_001add10_ptr3 *item_ptr;
  void *walk_ptr;
  (void) value;
  if (1 < ((s32) (((u32) ((__UINTPTR_TYPE__) value3)))))
  {
    FUN_0019f54c(&frame.slot_44, value4);
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_001add10_ptr, value4->ptr_4);
    item_ptr = (void *) (&value4->ptr_4);
    GT_STORE_P(frame.slot_40 , 0);
    GT_STORE_P(frame.slot_3c , 0);
    GT_STORE_P(frame.slot_38 , 0);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a10bc);
    }
    offset = GT_LOAD_FN(Vcall_001add10_1, GT_LOAD_P(Vtable_001add10_ptr, object_ptr->ptr_0)->ptr_78)(object_ptr);
    if (offset == 0)
    {
      walk_ptr = ((u8 *) value3) - 1;
      aux_ptr = (void *) ((__INTPTR_TYPE__) ((((u8 *) GT_LOAD_P(void, frame.slot_3c)) - ((u8 *) GT_LOAD_P(void, frame.slot_40))) >> 2));
      frame.slot_5c = 0;
      if (walk_ptr < aux_ptr)
      {
        FUN_10c2_003f5b6c(&frame.slot_40, GT_LOAD_P(void, frame.slot_40) + (((s32) ((__INTPTR_TYPE__) walk_ptr)) * 4), GT_LOAD_P(void, frame.slot_3c));
      }
      else
      {
        fn_str_vector_m_fill_insert_33d2_003f768c(&frame.slot_40, GT_LOAD_P(void, frame.slot_3c), ((u8 *) walk_ptr) - ((u8 *) aux_ptr), &frame.slot_5c);
      }
      scan_ptr = (void *) ((__INTPTR_TYPE__) 1);
      offset = 0;
      do
      {
        cursor = (void *) GT_LOAD_P(void, frame.slot_40);
        FUN_0019f54c(&frame.slot_50, item_ptr);
        *((u32 *) (cursor + offset)) = frame.slot_50;
        scan_ptr = scan_ptr + 1;
        FUN_002579ec(&frame.slot_50);
        offset = offset + 4;
        item_ptr = ((void *) item_ptr) + 4;
      }
      while (value3 != scan_ptr);
    }
    else
    {
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_001add10_ptr, value4->ptr_4);
      if (object_ptr == 0)
      {
        FUN_00257b7c(gen_str_004a10bc);
        offset = 0;
      }
      else
      {
        (void) offset;
      }
      aux_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_001add10_2, GT_LOAD_P(Vtable_001add10_ptr, object_ptr->ptr_0)->ptr_7c)(object_ptr));
      walk_ptr = (void *) ((__INTPTR_TYPE__) ((((u8 *) GT_LOAD_P(void, frame.slot_3c)) - ((u8 *) GT_LOAD_P(void, frame.slot_40))) >> 2));
      frame.slot_58 = 0;
      if (aux_ptr < walk_ptr)
      {
        FUN_f2f9_003f5b6c(&frame.slot_40, GT_LOAD_P(void, frame.slot_40) + (((s32) ((__INTPTR_TYPE__) aux_ptr)) * 4), GT_LOAD_P(void, frame.slot_3c));
      }
      else
      {
        fn_str_vector_m_fill_insert_33d2_003f768c(&frame.slot_40, GT_LOAD_P(void, frame.slot_3c), ((u8 *) aux_ptr) - ((u8 *) walk_ptr), &frame.slot_58);
      }
      if (aux_ptr != 0)
      {
        walk_ptr = 0;
        do
        {
          object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_001add10_ptr, item_ptr->ptr_0);
          data_ptr = GT_LOAD_P(void, frame.slot_40) + (((s32) ((__INTPTR_TYPE__) walk_ptr)) * 4);
          if (object_ptr == 0)
          {
            FUN_00257b7c(gen_str_004a10bc);
          }
          call_ptr = walk_ptr + 1;
          GT_LOAD_FN(Vcall_001add10_3, GT_LOAD_P(Vtable_001add10_ptr, object_ptr->ptr_0)->ptr_84)(frame.slot_4c, object_ptr, walk_ptr);
          FUN_0019f54c(&frame.slot_48, frame.slot_4c);
          *data_ptr = frame.slot_48;
          FUN_002579ec(&frame.slot_48);
          FUN_002579ec(frame.slot_4c);
          walk_ptr = call_ptr;
        }
        while (aux_ptr != call_ptr);
      }
    }
    FUN_001a7370(&frame.slot_54, value2);
    if (frame.slot_54 == 0)
    {
      FUN_70d5_00257b7c(gen_str_004a10c4, frame.slot_44);
    }
    FUN_001adcc8(frame.slot_54, frame.slot_44, &frame.slot_40);
    FUN_4202_002579ec(&frame.slot_54);
    FUN_003f4b48(GT_LOAD_P(void, frame.slot_40), GT_LOAD_P(void, frame.slot_3c), frame.slot_60);
    if (GT_LOAD_P(void, frame.slot_40) != 0)
    {
      thunk_FUN_00331254(GT_LOAD_P(void, frame.slot_40), ((((u8 *) GT_LOAD_P(void, frame.slot_38)) - ((u8 *) GT_LOAD_P(void, frame.slot_40))) >> 2) << 2, 4);
    }
    FUN_002579ec(&frame.slot_44);
  }
  return;
}
