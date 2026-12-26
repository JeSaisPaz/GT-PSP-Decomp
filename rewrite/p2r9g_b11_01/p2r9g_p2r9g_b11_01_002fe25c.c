/* GT PSP EBOOT 0x002fe25c - leaf helper */
#include "p2r9g_b11_01.h"
LocalView_p2r9g_b11_01_002fe25c_ptr *p2r9g_p2r9g_b11_01_002fe25c(Arg0Object_783577 *value)
{
  Frame_002fe25c frame;
  u8 *cursor;
  LocalView_p2r9g_b11_01_002fe25c_ptr *object_ptr;
  void *scan_ptr;
  scan_ptr = (void *) ((__INTPTR_TYPE__) ((s32) value->s16_88));
  frame.slot_7c = 0xffff;
  frame.slot_80 = 0xffff;
  if (scan_ptr == ((void *) ((__INTPTR_TYPE__) (-1))))
  {
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_01_002fe25c_ptr, value->ptr_80);
    if (object_ptr == GT_LOAD_P(void, value->voidptr_84))
    {
      fn_str_vector_m_insert_aux_00443728(((void *) value) + 0x7c, object_ptr, &frame.slot_80);
      cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b11_01_002fe25c_ptr, value->ptr_80);
      scan_ptr = cursor;
    }
    else
    {
      if (object_ptr == 0)
      {
        cursor = 0;
      }
      else
      {
        object_ptr->u32_0 = 0xffff;
        object_ptr->u16_4 = 0xffff;
        cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b11_01_002fe25c_ptr, value->ptr_80);
      }
      scan_ptr = cursor + 6;
      GT_STORE_P(value->ptr_80 , (void *) scan_ptr);
    }
    object_ptr = scan_ptr + (-6);
  }
  else
  {
    object_ptr = 0;
    if ((-1) < ((s32) ((__UINTPTR_TYPE__) scan_ptr)))
    {
      object_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b11_01_002fe25c_ptr, value->ptr_90)->voidptr_0) + (((s32) ((__INTPTR_TYPE__) scan_ptr)) * 6);
    }
    GT_STORE_P(frame.slot_74 , (void *) GT_LOAD_P(LocalView_p2r9g_b11_01_002fe25c_ptr, value->ptr_90));
    frame.slot_2c = 0;
    GT_STORE_P(frame.slot_60 , 0);
    frame.slot_6c = 0;
    if ((-1) < ((s32) ((__UINTPTR_TYPE__) scan_ptr)))
    {
      GT_STORE_P(frame.slot_60 , gt_ptr_from_u32(gt_u32_from_ptr(GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b11_01_002fe25c_ptr, frame.slot_74)->voidptr_0)) + (u32) (((s32) ((__INTPTR_TYPE__) scan_ptr)) * 6)));
    }
    frame.slot_3c = 0;
    frame.slot_5c = 0;
    GT_STORE_P(frame.slot_70 , (void *) object_ptr);
    GT_STORE_P(frame.slot_64 , (void *) GT_LOAD_P(LocalView_p2r9g_b11_01_002fe25c_ptr, frame.slot_74));
    GT_STORE_P(frame.slot_44 , (void *) GT_LOAD_P(LocalView_p2r9g_b11_01_002fe25c_ptr, frame.slot_74));
    GT_STORE_P(frame.slot_40 , (void *) GT_LOAD_P(LocalView_p2r9g_b11_01_002fe25c_ptr, frame.slot_60));
    GT_STORE_P(frame.slot_34 , (void *) GT_LOAD_P(LocalView_p2r9g_b11_01_002fe25c_ptr, frame.slot_74));
    GT_STORE_P(frame.slot_30 , (void *) object_ptr);
    FUN_00443dfc(frame.slot_20, &value->s16_88, frame.slot_68);
    object_ptr->u32_0 = frame.slot_80;
    object_ptr->u16_4 = frame.slot_7c;
  }
  return object_ptr;
}
