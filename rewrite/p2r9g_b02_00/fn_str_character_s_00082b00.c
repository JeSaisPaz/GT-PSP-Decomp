/* GT PSP EBOOT 0x00082b00 - leaf helper */
#include "p2r9g_b02_00.h"
u32 fn_str_character_s_00082b00(Arg0Object_05c0e3 *value, u32 value2, s8 *object3)
{
  Frame_00082b00 frame;
  s8 state;
  u32 result;
  void *cursor;
  LocalView_p2r9g_b02_00_00082b00_tmp3 *object_ptr;
  void *aux_ptr;
  u8 *temp_ptr;
  LocalView_p2r9g_b02_00_00082b00_ptr2 *item_ptr;
  void *scan_ptr;
  s8 buffer[128];
  item_ptr = (void *) (&value->ptr_68);
  result = 0;
  if ((GT_LOAD_P(LocalView_p2r9g_b02_00_00082b00_ptr2, value->ptr_68)->u16_26 & 1) == 0)
  {
    result = FUN_00331f60(object3);
    fn_str_basic_string_assign_003905c4(((void *) value) + 0x184, object3, result);
    frame.slot_1f0[0] = 0;
    object_ptr = 0;
    frame.slot_210[0] = 0;
    frame.slot_230[0] = 0;
    state = *object3;
    scan_ptr = 0;
    if (state != '\0')
    {
      object_ptr = (LocalView_p2r9g_b02_00_00082b00_tmp3 *) ((__INTPTR_TYPE__) (-1));
      aux_ptr = (void *) ((__INTPTR_TYPE__) (-1));
      cursor = 0;
      do
      {
        if (state == ':')
        {
          object_ptr = cursor;
        }
        else
          if (state == '%')
        {
          aux_ptr = cursor;
        }
        cursor = ((u8 *) cursor) + 1;
        state = object3[(__UINTPTR_TYPE__) cursor];
      }
      while (state != '\0');
      scan_ptr = 0;
      if ((-1) < ((s32) ((__UINTPTR_TYPE__) object_ptr)))
      {
        FUN_00375a88(frame.slot_230, object3, object_ptr);
        scan_ptr = ((void *) object_ptr) + 1;
        frame.slot_230[(__UINTPTR_TYPE__) object_ptr] = 0;
      }
      object_ptr = (LocalView_p2r9g_b02_00_00082b00_tmp3 *) ((__INTPTR_TYPE__) (((u8 *) cursor) - ((u8 *) scan_ptr)));
      if ((-1) < ((s32) ((__UINTPTR_TYPE__) aux_ptr)))
      {
        FUN_c4f7_00375a88(frame.slot_210, (s8 *) ((__INTPTR_TYPE__) (((u32) (((u32) ((__UINTPTR_TYPE__) object3)) + ((u32) ((__UINTPTR_TYPE__) aux_ptr)))) + 1)), (((u8 *) cursor) - ((u8 *) aux_ptr)) + (-1));
        object_ptr = (LocalView_p2r9g_b02_00_00082b00_tmp3 *) ((__INTPTR_TYPE__) (((u8 *) aux_ptr) - ((u8 *) scan_ptr)));
        frame.slot_210[(((u8 *) cursor) - ((u8 *) aux_ptr)) + (-1)] = 0;
      }
    }
    FUN_00375a88(frame.slot_1f0, ((u32) ((__UINTPTR_TYPE__) object3)) + scan_ptr, object_ptr);
    frame.slot_1f0[(__UINTPTR_TYPE__) object_ptr] = 0;
    object_ptr = (void *) FUN_00331fd8(frame.slot_230, gen_arru8_0049c6c0);
    if (object_ptr == 0)
    {
      object3 = buffer;
      FUN_00333640(object3, gen_str_0049c6c8, frame.slot_1f0);
      object_ptr = (void *) FUN_00066f64(value2);
      temp_ptr = 0;
      if (object_ptr != 0)
      {
        temp_ptr = (void *) frame.slot_b0;
        FUN_00333640(temp_ptr, gen_str_0049c6d8, frame.slot_1f0);
      }
    }
    else
    {
      object_ptr = (void *) FUN_00331fd8(frame.slot_230, gen_arru8_0049c700);
      temp_ptr = 0;
      if (object_ptr == 0)
      {
        object3 = buffer;
        FUN_00377b6c(object3, frame.slot_1f0);
      }
    }
    GT_LOAD_P(LocalView_p2r9g_b02_00_00082b00_tmp3, item_ptr->ptr_0)->u32_24 = GT_LOAD_P(LocalView_p2r9g_b02_00_00082b00_tmp3, item_ptr->ptr_0)->u32_24 | 0x10000;
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b02_00_00082b00_tmp3, item_ptr->ptr_0);
    result = FUN_000670a4(value2);
    object_ptr->u32_8 = result;
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b02_00_00082b00_tmp3, item_ptr->ptr_0);
    result = FUN_000670c8(value2, 0);
    object_ptr->u32_4 = result;
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b02_00_00082b00_tmp3, item_ptr->ptr_0);
    if (temp_ptr == 0)
    {
      object_ptr->u8_24 = 1;
      result = FUN_00331f60(object3);
      fn_str_basic_string_assign_003905c4(((void *) object_ptr) + 0xc, object3, result);
    }
    else
    {
      object_ptr->u8_24 = 2;
      result = FUN_00331f60(temp_ptr);
      fn_str_basic_string_assign_c4f7_003905c4(((void *) object_ptr) + 0xc, temp_ptr, result);
      result = FUN_00331f60(object3);
      fn_str_basic_string_assign_003905c4(((void *) object_ptr) + 0x10, object3, result);
    }
    FUN_003a3404(item_ptr);
    result = FUN_00331f60(frame.slot_210);
    fn_str_basic_string_assign_c4f7_003905c4((Arg0Object_05c0e3 *) (((u8 *) value) + 0x188), frame.slot_210, result);
    FUN_00067c14(value2);
    FUN_00081994(value, value2);
    result = 1;
  }
  return result;
}
