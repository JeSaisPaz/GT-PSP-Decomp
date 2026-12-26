/* GT PSP EBOOT 0x00079f4c - leaf helper */
#include "p2r9g_b01_00.h"
u32 fn_str_scene_script_s_00079f4c(Arg0Object_0ab0b2 *value, s8 *object2)
{
  Frame_00079f4c frame;
  s8 state;
  u32 result;
  void *cursor;
  LocalView_p2r9g_b01_00_00079f4c_tmp3 *object_ptr;
  void *aux_ptr;
  LocalView_p2r9g_b01_00_00079f4c_ptr *item_ptr;
  u8 *temp_ptr;
  void *scan_ptr;
  s8 buffer[128];
  item_ptr = (void *) (&value->ptr_58);
  if ((GT_LOAD_P(LocalView_p2r9g_b01_00_00079f4c_ptr, value->ptr_58)->u16_26 & 1) != 0)
    goto label_1;
  frame.slot_1f0[0] = 0;
  object_ptr = 0;
  frame.slot_210[0] = 0;
  frame.slot_230[0] = 0;
  state = *object2;
  scan_ptr = 0;
  if (state != '\0')
  {
    aux_ptr = (void *) ((__INTPTR_TYPE__) (-1));
    cursor = 0;
    object_ptr = (LocalView_p2r9g_b01_00_00079f4c_tmp3 *) ((__INTPTR_TYPE__) (-1));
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
      state = object2[(__UINTPTR_TYPE__) cursor];
    }
    while (state != '\0');
    scan_ptr = 0;
    if ((-1) < ((s32) ((__UINTPTR_TYPE__) object_ptr)))
    {
      FUN_00375a88(frame.slot_230, object2, object_ptr);
      scan_ptr = ((void *) object_ptr) + 1;
      frame.slot_230[(__UINTPTR_TYPE__) object_ptr] = 0;
    }
    object_ptr = (LocalView_p2r9g_b01_00_00079f4c_tmp3 *) ((__INTPTR_TYPE__) (((u8 *) cursor) - ((u8 *) scan_ptr)));
    if ((-1) < ((s32) ((__UINTPTR_TYPE__) aux_ptr)))
    {
      FUN_c4f7_00375a88(frame.slot_210, (s8 *) ((__INTPTR_TYPE__) (((u32) (((u32) ((__UINTPTR_TYPE__) object2)) + ((u32) ((__UINTPTR_TYPE__) aux_ptr)))) + 1)), (((u8 *) cursor) - ((u8 *) aux_ptr)) + (-1));
      object_ptr = (LocalView_p2r9g_b01_00_00079f4c_tmp3 *) ((__INTPTR_TYPE__) (((u8 *) aux_ptr) - ((u8 *) scan_ptr)));
      frame.slot_210[(((u8 *) cursor) - ((u8 *) aux_ptr)) + (-1)] = 0;
    }
  }
  FUN_00375a88(frame.slot_1f0, ((u32) ((__UINTPTR_TYPE__) object2)) + scan_ptr, object_ptr);
  frame.slot_1f0[(__UINTPTR_TYPE__) object_ptr] = 0;
  object_ptr = (void *) FUN_00331fd8(frame.slot_230, gen_arru8_0049c338);
  temp_ptr = 0;
  if (object_ptr == 0)
  {
    object2 = buffer;
    FUN_00333640(object2, gen_str_0049c340, frame.slot_1f0);
    object_ptr = (void *) FUN_7699_00066f64(value->u32_60);
    if (object_ptr != 0)
    {
      temp_ptr = (void *) frame.slot_b0;
      FUN_00333640(temp_ptr, gen_str_0049c354, frame.slot_1f0);
      goto label_2;
    }
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00079f4c_tmp3, item_ptr->ptr_0);
  }
  else
  {
    label_2:
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00079f4c_tmp3, item_ptr->ptr_0);

  }
  object_ptr->u32_24 = object_ptr->u32_24 | 0x10000;
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00079f4c_tmp3, item_ptr->ptr_0);
  result = FUN_e041_000670a4(value->u32_60);
  object_ptr->u32_8 = result;
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00079f4c_tmp3, item_ptr->ptr_0);
  result = FUN_000670c8(value->u32_60, 0);
  object_ptr->u32_4 = result;
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00079f4c_tmp3, item_ptr->ptr_0);
  if (temp_ptr == 0)
  {
    object_ptr->u8_24 = 1;
    result = FUN_00331f60(object2);
    fn_str_basic_string_assign_9dd0_003905c4(((void *) object_ptr) + 0xc, object2, result);
  }
  else
  {
    object_ptr->u8_24 = 2;
    result = FUN_00331f60(temp_ptr);
    fn_str_basic_string_assign_003905c4(((void *) object_ptr) + 0xc, temp_ptr, result);
    result = FUN_00331f60(object2);
    fn_str_basic_string_assign_9dd0_003905c4(((void *) object_ptr) + 0x10, object2, result);
  }
  FUN_003a02d0(item_ptr);
  FUN_5ca4_00067c14(value->u32_60);
  label_1:
  return (u16) (GT_LOAD_P(LocalView_p2r9g_b01_00_00079f4c_tmp3, item_ptr->ptr_0)->u16_26 & 1);

}
