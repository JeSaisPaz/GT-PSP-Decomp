/* GT PSP EBOOT 0x00334568 - leaf helper */
#include "p2r9g_b12_00.h"
LocalView_p2r9g_b12_00_00334568_tmp5 *p2r9g_p2r9g_b12_00_00334568(Arg0Object_79e316 *object, u32 value2)
{
  Frame_00334568 frame;
  u8 word;
  u32 result;
  void *cursor;
  u32 *aux_ptr;
  void *scan_ptr;
  LocalView_p2r9g_b12_00_00334568_ptr2 *object_ptr;
  u32 offset;
  LocalView_p2r9g_b12_00_00334568_ptr3 *item_ptr;
  LocalView_p2r9g_b12_00_00334568_tmp5 *node_ptr;
  frame.slot_40 = object->u32_0;
  frame.slot_3c = 0;
  GT_STORE_P(frame.slot_34 , (void *) gen_tbl_004d68e8);
  frame.slot_38 = 0;
  GT_STORE_P(frame.slot_30 , 0);
  fn_str_extra_character_at_end_of_pa_00335804(&frame.slot_48, &frame.slot_40, value2);
  if (GT_LOAD_P(LocalView_p2r9g_b12_00_00334568_tmp5, frame.slot_44) == 0)
  {
    FUN_003363d0(gen_str_004b1568);
    node_ptr = 0;
  }
  else
  {
    node_ptr = (void *) FUN_00333b44(&frame.slot_48);
    node_ptr = ((void *) node_ptr) + 2;
    result = FUN_9521_0036061c(((s32) ((__INTPTR_TYPE__) node_ptr)) * 4);
    object->u32_4 = result;
    if (node_ptr != 0)
    {
      scan_ptr = 0;
      do
      {
        cursor = (void *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) scan_ptr)) * 4));
        scan_ptr = scan_ptr + 1;
        *((u32 *) (((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(void, object->voidptr_4))) + cursor)) = 0;
      }
      while (node_ptr != scan_ptr);
    }
    result = FUN_00333b34(object);
    object->u32_8 = result;
    result = FUN_00333b34(object);
    object->u32_c = result;
    FUN_00334160(object, &frame.slot_48, object->u32_8, result);
    GT_STORE_P(frame.slot_50 , (void *) gen_tbl_004d6908);
    GT_STORE_P(frame.slot_4c , 0);
    if (((void *) (&frame.slot_48)) != (&frame.slot_50))
    {
      if ((GT_LOAD_P(LocalView_p2r9g_b12_00_00334568_tmp5, frame.slot_44) != 0) && ((node_ptr = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b12_00_00334568_tmp5, frame.slot_44))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b12_00_00334568_tmp5, frame.slot_44))[1], (void *) (((void *) node_ptr) + (-1))), ((__UINTPTR_TYPE__) (((void *) node_ptr) + (-1))) == 0)))
      {
        GT_LOAD_FN(Vcall_00334568_1, GT_LOAD_P(Vtable_00334568_obj1, ((LocalView_p2r9g_b12_00_00334568_obj1 *) GT_LOAD_P(LocalView_p2r9g_b12_00_00334568_tmp5, frame.slot_44))->ptr_0)->ptr_4)(((LocalView_p2r9g_b12_00_00334568_obj1 *) GT_LOAD_P(LocalView_p2r9g_b12_00_00334568_tmp5, frame.slot_44)));
      }
      GT_STORE_P(frame.slot_44 , (void *) GT_LOAD_P(LocalView_p2r9g_b12_00_00334568_tmp5, frame.slot_4c));
      if (GT_LOAD_P(LocalView_p2r9g_b12_00_00334568_tmp5, frame.slot_4c) != 0)
      {
        ((u32 *) GT_LOAD_P(LocalView_p2r9g_b12_00_00334568_tmp5, frame.slot_4c))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9g_b12_00_00334568_tmp5, frame.slot_4c))[1] + 1;
      }
    }
    GT_STORE_P(frame.slot_50 , (void *) gen_tbl_004d68f8);
    if ((GT_LOAD_P(LocalView_p2r9g_b12_00_00334568_tmp5, frame.slot_4c) != 0) && ((node_ptr = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b12_00_00334568_tmp5, frame.slot_4c))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b12_00_00334568_tmp5, frame.slot_4c))[1], (void *) (((void *) node_ptr) + (-1))), ((__UINTPTR_TYPE__) (((void *) node_ptr) + (-1))) == 0)))
    {
      GT_LOAD_FN(Vcall_00334568_1, GT_LOAD_P(Vtable_00334568_obj2, ((LocalView_p2r9g_b12_00_00334568_obj2 *) GT_LOAD_P(LocalView_p2r9g_b12_00_00334568_tmp5, frame.slot_4c))->ptr_0)->ptr_4)(((LocalView_p2r9g_b12_00_00334568_obj2 *) GT_LOAD_P(LocalView_p2r9g_b12_00_00334568_tmp5, frame.slot_4c)));
    }
    result = FUN_003394b8(object);
    FUN_0033446c(object);
    node_ptr = (void *) FUN_0035e344(0x10);
    FUN_00333710(node_ptr);
    item_ptr = (void *) (&object->u32_14);
    node_ptr->u32_c = result;
    node_ptr->s32_8 = ((s32) (object->u32_18 - object->u32_14)) >> 4;
    scan_ptr = (void *) ((__INTPTR_TYPE__) (((s32) (object->u32_18 - object->u32_14)) >> 4));
    if (scan_ptr != 0)
    {
      aux_ptr = (void *) FUN_7699_0036061c(((u32) ((__UINTPTR_TYPE__) scan_ptr)) << 3);
      if (scan_ptr != 0)
      {
        cursor = 0;
        object_ptr = (void *) aux_ptr;
        do
        {
          cursor = cursor + 1;
          object_ptr->u32_0 = 0;
          object_ptr->u8_4 = 0;
          object_ptr = (LocalView_p2r9g_b12_00_00334568_ptr2 *) (((u8 *) object_ptr) + 8);
        }
        while (scan_ptr != cursor);
      }
      offset = 0;
      GT_STORE_P(node_ptr->ptr_4 , (void *) aux_ptr);
      while (1)
      {
        scan_ptr = (void *) ((__INTPTR_TYPE__) (offset * 0x10));
        cursor = (void *) ((__INTPTR_TYPE__) (offset * 8));
        word = ((u32) ((object->u32_18 - item_ptr->s32_0) >> 4)) <= offset;
        offset = offset + 1;
        if (word)
          break;
        *(((u8 *) (((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(void, node_ptr->voidptr_4))) + cursor)) + 4) = *(((u8 *) (((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(void, item_ptr->voidptr_0))) + scan_ptr)) + 8);
        *((u32 *) (((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(void, node_ptr->voidptr_4))) + cursor)) = *((u32 *) (((u8 *) (((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(void, item_ptr->voidptr_0))) + scan_ptr)) + 0xc));
        *(((u8 *) (((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(void, item_ptr->voidptr_0))) + scan_ptr)) + 9) = 0;
      }

    }
  }
  GT_STORE_P(frame.slot_48 , (void *) gen_tbl_004d68f8);
  if ((GT_LOAD_P(LocalView_p2r9g_b12_00_00334568_tmp5, frame.slot_44) != 0) && ((scan_ptr = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b12_00_00334568_tmp5, frame.slot_44))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b12_00_00334568_tmp5, frame.slot_44))[1], (void *) (scan_ptr + (-1))), ((__UINTPTR_TYPE__) (scan_ptr + (-1))) == 0)))
  {
    GT_LOAD_FN(Vcall_00334568_1, GT_LOAD_P(Vtable_00334568_obj1, ((LocalView_p2r9g_b12_00_00334568_obj1 *) GT_LOAD_P(LocalView_p2r9g_b12_00_00334568_tmp5, frame.slot_44))->ptr_0)->ptr_4)(((LocalView_p2r9g_b12_00_00334568_obj1 *) GT_LOAD_P(LocalView_p2r9g_b12_00_00334568_tmp5, frame.slot_44)));
  }
  GT_STORE_P(frame.slot_34 , (void *) gen_tbl_004d68f8);
  if ((GT_LOAD_P(LocalView_p2r9g_b12_00_00334568_obj3, frame.slot_30) != 0) && ((scan_ptr = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b12_00_00334568_obj3, frame.slot_30))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b12_00_00334568_obj3, frame.slot_30))[1], (void *) ((void *) ((void *) (scan_ptr + (-1))))), ((__UINTPTR_TYPE__) (scan_ptr + (-1))) == 0)))
  {
    GT_LOAD_FN(Vcall_00334568_1, GT_LOAD_P(Vtable_00334568_obj3, ((LocalView_p2r9g_b12_00_00334568_obj3 *) GT_LOAD_P(LocalView_p2r9g_b12_00_00334568_obj3, frame.slot_30))->ptr_0)->ptr_4)(((LocalView_p2r9g_b12_00_00334568_obj3 *) GT_LOAD_P(LocalView_p2r9g_b12_00_00334568_obj3, frame.slot_30)));
  }
  return node_ptr;
}
