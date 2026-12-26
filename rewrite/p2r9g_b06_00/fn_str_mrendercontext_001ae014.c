/* GT PSP EBOOT 0x001ae014 - leaf helper */
#include "p2r9g_b06_00.h"
void fn_str_mrendercontext_001ae014(u32 value, u32 value2, u32 value3, Arg3Object_5d768a *object4)
{
  Frame_001ae014 frame;
  s32 state;
  void *cursor;
  LocalView_p2r9g_b06_00_001ae014_ptr *object_ptr;
  void *temp_ptr;
  u32 *call_ptr;
  void *scan_ptr;
  (void) value;
  if (0 < ((s32) value3))
  {
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_001ae014_ptr, object4->ptr_0);
    GT_STORE_P(frame.slot_44 , 0);
    GT_STORE_P(frame.slot_40 , 0);
    GT_STORE_P(frame.slot_3c , 0);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a10bc);
    }
    state = GT_LOAD_FN(Vcall_001ae014_1, GT_LOAD_P(Vtable_001ae014_ptr, object_ptr->ptr_0)->ptr_78)(object_ptr);
    if (state == 0)
    {
      cursor = (void *) ((__INTPTR_TYPE__) ((((u8 *) GT_LOAD_P(void, frame.slot_40)) - ((u8 *) GT_LOAD_P(void, frame.slot_44))) >> 2));
      frame.slot_5c = 0;
      if (value3 < ((u32) ((__UINTPTR_TYPE__) cursor)))
      {
        FUN_f2f9_003f5b6c(&frame.slot_44, GT_LOAD_P(void, frame.slot_44) + (value3 * 4), GT_LOAD_P(void, frame.slot_40));
      }
      else
      {
        fn_str_vector_m_fill_insert_7ecb_fixf03137_003f768c(&frame.slot_44, GT_LOAD_P(void, frame.slot_40), value3 - ((s32) ((__INTPTR_TYPE__) cursor)), &frame.slot_5c);
      }
      cursor = 0;
      do
      {
        call_ptr = GT_LOAD_P(void, frame.slot_44) + (((s32) ((__INTPTR_TYPE__) cursor)) * 4);
        FUN_0019f54c(&frame.slot_50, object4);
        cursor = cursor + 1;
        *call_ptr = frame.slot_50;
        FUN_002579ec(&frame.slot_50);
        object4 = ((void *) object4) + 4;
      }
      while (value3 != ((u32) ((__UINTPTR_TYPE__) cursor)));
    }
    else
    {
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_001ae014_ptr, object4->ptr_0);
      if (object_ptr == 0)
      {
        FUN_00257b7c(gen_str_004a10bc);
        state = 0;
      }
      else
      {
        (void) state;
      }
      cursor = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_001ae014_2, GT_LOAD_P(Vtable_001ae014_ptr, object_ptr->ptr_0)->ptr_7c)(object_ptr));
      scan_ptr = (void *) ((__INTPTR_TYPE__) ((((u8 *) GT_LOAD_P(void, frame.slot_40)) - ((u8 *) GT_LOAD_P(void, frame.slot_44))) >> 2));
      frame.slot_58 = 0;
      if (cursor < scan_ptr)
      {
        FUN_f2f9_003f5b6c(&frame.slot_44, GT_LOAD_P(void, frame.slot_44) + (((s32) ((__INTPTR_TYPE__) cursor)) * 4), GT_LOAD_P(void, frame.slot_40));
      }
      else
      {
        fn_str_vector_m_fill_insert_33d2_003f768c(&frame.slot_44, GT_LOAD_P(void, frame.slot_40), ((u8 *) cursor) - ((u8 *) scan_ptr), &frame.slot_58);
      }
      if (cursor != 0)
      {
        scan_ptr = 0;
        do
        {
          object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_001ae014_ptr, object4->ptr_0);
          call_ptr = GT_LOAD_P(void, frame.slot_44) + (((s32) ((__INTPTR_TYPE__) scan_ptr)) * 4);
          if (object_ptr == 0)
          {
            FUN_00257b7c(gen_str_004a10bc);
          }
          temp_ptr = scan_ptr + 1;
          GT_LOAD_FN(Vcall_001ae014_3, GT_LOAD_P(Vtable_001ae014_ptr, object_ptr->ptr_0)->ptr_84)(frame.slot_4c, object_ptr, scan_ptr);
          FUN_0019f54c(&frame.slot_48, frame.slot_4c);
          *call_ptr = frame.slot_48;
          FUN_002579ec(&frame.slot_48);
          FUN_002579ec(frame.slot_4c);
          scan_ptr = temp_ptr;
        }
        while (cursor != temp_ptr);
      }
    }
    FUN_001a7370(&frame.slot_54, value2);
    if (frame.slot_54 == 0)
    {
      FUN_6c6e_00257b7c(gen_str_004a10c4, &frame.slot_44);
    }
    FUN_001adfcc(frame.slot_54, &frame.slot_44);
    FUN_4202_002579ec(&frame.slot_54);
    FUN_003f4b48(GT_LOAD_P(void, frame.slot_44), GT_LOAD_P(void, frame.slot_40), frame.slot_60);
    if (GT_LOAD_P(void, frame.slot_44) != 0)
    {
      thunk_FUN_00331254(GT_LOAD_P(void, frame.slot_44), ((((u8 *) GT_LOAD_P(void, frame.slot_3c)) - ((u8 *) GT_LOAD_P(void, frame.slot_44))) >> 2) << 2, 4);
    }
  }
  return;
}
