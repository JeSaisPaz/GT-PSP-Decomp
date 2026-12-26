/* GT PSP EBOOT 0x002fd934 - leaf helper */
#include "p2r9g_b11_01.h"
LocalView_p2r9g_b11_01_002fd934_ptr *p2r9g_p2r9g_b11_01_002fd934(Arg0Object_a11094 *value, s16 value2, u16 value3)
{
  Frame_002fd934 frame;
  LocalView_p2r9g_b11_01_002fd934_ptr *object_ptr;
  u8 *cursor;
  void *scan_ptr;
  scan_ptr = (void *) ((__INTPTR_TYPE__) ((s32) value->s16_50));
  frame.slot_80 = (((u32) ((u16) value3)) << 16) | ((u16) (value2 << 1));
  frame.slot_7c = 0xffffffff;
  if (scan_ptr == ((void *) ((__INTPTR_TYPE__) (-1))))
  {
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_01_002fd934_ptr, value->ptr_48);
    if (object_ptr == GT_LOAD_P(void, value->voidptr_4c))
    {
      fn_str_vector_m_insert_aux_00443c08(((void *) value) + 0x44, object_ptr, &frame.slot_80);
      cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b11_01_002fd934_ptr, value->ptr_48);
      scan_ptr = cursor;
    }
    else
    {
      cursor = 0;
      if (object_ptr != 0)
      {
        object_ptr->u32_0 = frame.slot_80;
        object_ptr->u32_4 = 0xffffffff;
        cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b11_01_002fd934_ptr, value->ptr_48);
      }
      scan_ptr = cursor + 8;
      GT_STORE_P(value->ptr_48 , (void *) scan_ptr);
    }
    object_ptr = scan_ptr + (-8);
  }
  else
  {
    object_ptr = 0;
    if ((-1) < ((s32) ((__UINTPTR_TYPE__) scan_ptr)))
    {
      object_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b11_01_002fd934_ptr, value->ptr_58)->voidptr_0) + (((s32) ((__INTPTR_TYPE__) scan_ptr)) * 8);
    }
    GT_STORE_P(frame.slot_74 , (void *) GT_LOAD_P(LocalView_p2r9g_b11_01_002fd934_ptr, value->ptr_58));
    frame.slot_2c = 0;
    GT_STORE_P(frame.slot_60 , 0);
    frame.slot_6c = 0;
    if ((-1) < ((s32) ((__UINTPTR_TYPE__) scan_ptr)))
    {
      GT_STORE_P(frame.slot_60 , gt_ptr_from_u32(gt_u32_from_ptr(GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b11_01_002fd934_ptr, frame.slot_74)->voidptr_0)) + (u32) (((s32) ((__INTPTR_TYPE__) scan_ptr)) * 8)));
    }
    frame.slot_3c = 0;
    frame.slot_5c = 0;
    GT_STORE_P(frame.slot_70 , (void *) object_ptr);
    GT_STORE_P(frame.slot_64 , (void *) GT_LOAD_P(LocalView_p2r9g_b11_01_002fd934_ptr, frame.slot_74));
    GT_STORE_P(frame.slot_44 , (void *) GT_LOAD_P(LocalView_p2r9g_b11_01_002fd934_ptr, frame.slot_74));
    GT_STORE_P(frame.slot_40 , (void *) GT_LOAD_P(LocalView_p2r9g_b11_01_002fd934_ptr, frame.slot_60));
    GT_STORE_P(frame.slot_34 , (void *) GT_LOAD_P(LocalView_p2r9g_b11_01_002fd934_ptr, frame.slot_74));
    GT_STORE_P(frame.slot_30 , (void *) object_ptr);
    FUN_59ad_00442854(frame.slot_20, &value->s16_50, frame.slot_68);
    object_ptr->u32_0 = frame.slot_80;
    object_ptr->u32_4 = frame.slot_7c;
  }
  return object_ptr;
}
