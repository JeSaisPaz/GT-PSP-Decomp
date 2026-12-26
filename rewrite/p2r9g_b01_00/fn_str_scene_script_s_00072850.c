/* GT PSP EBOOT 0x00072850 - leaf helper */
#include "p2r9g_b01_00.h"
u32 fn_str_scene_script_s_00072850(Arg0Object_336616 *object, s8 *object2)
{
  Frame_00072850 frame;
  s8 state;
  u32 result;
  void *cursor;
  LocalView_p2r9g_b01_00_00072850_tmp3 *object_ptr;
  void *aux_ptr;
  LocalView_p2r9g_b01_00_00072850_ptr3 *item_ptr;
  u8 *temp_ptr;
  LocalView_p2r9g_b01_00_00072850_tmp5 *node_ptr;
  LocalView_p2r9g_b01_00_00072850_ptr3 *record_ptr;
  s8 buffer[128];
  record_ptr = (void *) (&object->u32_82c);
  if (object->u32_82c == 5)
  {
    return 0;
  }
  if (((*((u16 *) ((__INTPTR_TYPE__) (((u32 *) record_ptr)[(object->u32_82c * 2) + 1] + 0x26)))) & 1) != 0)
  {
    return 0;
  }
  frame.slot_1f0[0] = 0;
  object_ptr = 0;
  frame.slot_210[0] = 0;
  frame.slot_230[0] = 0;
  state = *object2;
  node_ptr = 0;
  if (state != '\0')
  {
    object_ptr = (LocalView_p2r9g_b01_00_00072850_tmp3 *) ((__INTPTR_TYPE__) (-1));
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
      state = object2[(__UINTPTR_TYPE__) cursor];
      node_ptr = 0;
    }
    while (state != '\0');
    if ((-1) < ((s32) ((__UINTPTR_TYPE__) object_ptr)))
    {
      FUN_00375a88(frame.slot_230, object2, object_ptr);
      node_ptr = ((void *) object_ptr) + 1;
      frame.slot_230[(__UINTPTR_TYPE__) object_ptr] = 0;
    }
    object_ptr = (LocalView_p2r9g_b01_00_00072850_tmp3 *) ((__INTPTR_TYPE__) (((u8 *) cursor) - ((u8 *) node_ptr)));
    if ((-1) < ((s32) ((__UINTPTR_TYPE__) aux_ptr)))
    {
      FUN_c4f7_00375a88(frame.slot_210, (s8 *) ((__INTPTR_TYPE__) (((u32) (((u32) ((__UINTPTR_TYPE__) object2)) + ((u32) ((__UINTPTR_TYPE__) aux_ptr)))) + 1)), (((u8 *) cursor) - ((u8 *) aux_ptr)) + (-1));
      object_ptr = (LocalView_p2r9g_b01_00_00072850_tmp3 *) ((__INTPTR_TYPE__) (((u8 *) aux_ptr) - ((u8 *) node_ptr)));
      frame.slot_210[(((u8 *) cursor) - ((u8 *) aux_ptr)) + (-1)] = 0;
    }
  }
  FUN_fixf3244a_00375a88(frame.slot_1f0, ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) object2) + (u32) (__UINTPTR_TYPE__) node_ptr)), object_ptr);
  frame.slot_1f0[(__UINTPTR_TYPE__) object_ptr] = 0;
  object_ptr = (void *) FUN_00331fd8(frame.slot_230, gen_arru8_0049c010);
  temp_ptr = 0;
  if (object_ptr == 0)
  {
    object2 = buffer;
    FUN_00333640(object2, gen_str_0049c018, frame.slot_1f0);
    object_ptr = (void *) FUN_7699_00066f64(object->u32_0);
    if (object_ptr == 0)
    {
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00072850_tmp3, record_ptr->ptr_0);
      goto label_1;
    }
    temp_ptr = (void *) frame.slot_b0;
    FUN_00333640(temp_ptr, gen_str_0049c02c, frame.slot_1f0);
  }
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00072850_tmp3, record_ptr->ptr_0);
  label_1:
  item_ptr = (LocalView_p2r9g_b01_00_00072850_ptr3 *) (((u8 *) (((void *) record_ptr) + ((((s32) ((__INTPTR_TYPE__) object_ptr)) * 2) * 4))) + 4);

  *((u32 *) ((__INTPTR_TYPE__) (((u32 *) record_ptr)[(((s32) ((__INTPTR_TYPE__) object_ptr)) * 2) + 1] + 0x24))) = (*((u32 *) ((__INTPTR_TYPE__) (((u32 *) record_ptr)[(((s32) ((__INTPTR_TYPE__) object_ptr)) * 2) + 1] + 0x24)))) | 0x10000;
  node_ptr = (LocalView_p2r9g_b01_00_00072850_tmp5 *) GT_LOAD_P(void, ((GT_PTR32(void) *) record_ptr)[(((s32) ((__INTPTR_TYPE__) object_ptr)) * 2) + 1]);
  result = FUN_e041_000670a4(object->u32_0);
  node_ptr->u32_8 = result;
  node_ptr = (LocalView_p2r9g_b01_00_00072850_tmp5 *) GT_LOAD_P(void, ((GT_PTR32(void) *) record_ptr)[(((s32) ((__INTPTR_TYPE__) object_ptr)) * 2) + 1]);
  result = FUN_000670c8(object->u32_0, 0);
  node_ptr->u32_4 = result;
  object_ptr = (LocalView_p2r9g_b01_00_00072850_tmp3 *) GT_LOAD_P(void, ((GT_PTR32(void) *) record_ptr)[(((s32) ((__INTPTR_TYPE__) object_ptr)) * 2) + 1]);
  if (temp_ptr == 0)
  {
    object_ptr->u8_24 = 1;
    result = FUN_00331f60(object2);
    fn_str_basic_string_assign_9dd0_003905c4(((void *) object_ptr) + 0xc, object2, result);
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00072850_tmp3, item_ptr->ptr_0);
  }
  else
  {
    object_ptr->u8_24 = 2;
    result = FUN_00331f60(temp_ptr);
    fn_str_basic_string_assign_003905c4(((void *) object_ptr) + 0xc, temp_ptr, result);
    result = FUN_00331f60(object2);
    fn_str_basic_string_assign_9dd0_003905c4(((void *) object_ptr) + 0x10, object2, result);
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_00072850_tmp3, item_ptr->ptr_0);
  }
  object_ptr->u32_34 = object->u32_4;
  result = FUN_00331f60(object2);
  fn_str_basic_string_assign_1926_003905c4((void *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00072850_tmp3, item_ptr->ptr_0)) + 0x30), object2, result);
  object_ptr = (void *) FUN_00395550((void *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00072850_tmp3, item_ptr->ptr_0)) + 0x30), 0x2f, 0xffffffff);
  if (object_ptr != ((void *) ((__INTPTR_TYPE__) (-1))))
  {
    fn_str_basic_string_erase_00395e48((void *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b01_00_00072850_tmp3, item_ptr->ptr_0)) + 0x30), (LocalView_p2r9g_b01_00_00072850_tmp3 *) (((u8 *) object_ptr) + 1), 0);
  }
  FUN_00396258(item_ptr);
  FUN_00067c38(object->u32_0);
  FUN_5ca4_00067c14(object->u32_0);
  return 1;
}
