/* GT PSP EBOOT 0x003d9d68 - leaf helper */
#include "p2r9g_b15_00.h"
void fn_str_vector_m_fill_insert_003d9d68(Arg0Object_5cfe6f *object, void *value2, void *value3, Arg3Object_1cc627 *object4)
{
  Frame_003d9d68 frame;
  u32 *aux_ptr;
  void *temp_ptr;
  u8 *cursor;
  void *scan_ptr;
  void *call_ptr;
  u8 *walk_ptr;
  s32 offset;
  void *offset_ptr;
  u8 *position_ptr;
  u8 *value2_bytes = (u8 *) value2;
  GT_STORE_P(((GT_PTR32(void) *) frame.slot_30)[0], (void *) value3);
  if (value3 == 0)
  {
    return;
  }
  walk_ptr = (void *) GT_LOAD_P(void, object->voidptr_4);
  if (((u32) ((__UINTPTR_TYPE__) value3)) <= ((u32) ((((u8 *) GT_LOAD_P(void, object->voidptr_8)) - walk_ptr) >> 1)))
  {
    frame.slot_38 = object4->u8_1;
    frame.slot_39 = object4->u8_0;
    scan_ptr = (void *) ((__INTPTR_TYPE__) ((walk_ptr - value2_bytes) >> 1));
    if (scan_ptr <= value3)
    {
      FUN_003d9948(walk_ptr, ((u8 *) value3) - ((u8 *) scan_ptr), &frame.slot_39, &frame.slot_3b);
      call_ptr = GT_LOAD_P(void, object->voidptr_4) + (((s32) (((u32 *) frame.slot_30)[0] - ((s32) ((__INTPTR_TYPE__) scan_ptr)))) * 2);
      GT_STORE_P(object->ptr_4 , (void *) call_ptr);
      FUN_003d9a3c(value2, walk_ptr, call_ptr, &frame.slot_3c);
      GT_STORE_P(object->ptr_4 , gt_ptr_from_u32(gt_u32_from_ptr(GT_LOAD_P(void, object->voidptr_4)) + (u32) (((s32) ((__INTPTR_TYPE__) scan_ptr)) * 2)));
      FUN_003d9a10(value2, walk_ptr, &frame.slot_39);
      return;
    }
    FUN_003d9978(walk_ptr + (((s32) ((__INTPTR_TYPE__) value3)) * (-2)), walk_ptr, walk_ptr, &frame.slot_3a);
    call_ptr = (void *) ((__INTPTR_TYPE__) (((walk_ptr + ((s32) (((u32 *) frame.slot_30)[0] * (-2)))) - value2_bytes) >> 1));
    GT_STORE_P(object->ptr_4 , (void *) (GT_LOAD_P(void, object->voidptr_4) + (((u32 *) frame.slot_30)[0] * 2)));
    if (call_ptr != 0)
    {
      offset_ptr = 0;
      cursor = walk_ptr + ((s32) (((u32 *) frame.slot_30)[0] * (-2)));
      do
      {
        offset_ptr = offset_ptr + 1;
        walk_ptr[-2] = cursor[-2];
        walk_ptr[-1] = cursor[-1];
        cursor = cursor + (-2);
        walk_ptr = walk_ptr + (-2);
      }
      while (call_ptr != offset_ptr);
    }
    FUN_003d9a10(value2, (void *) (value2_bytes + (((u32 *) frame.slot_30)[0] * 2)), &frame.slot_39);
    return;
  }
  call_ptr = (void *) GT_LOAD_P(void, object->voidptr_0);
  scan_ptr = (void *) ((__INTPTR_TYPE__) ((walk_ptr - ((u8 *) call_ptr)) >> 1));
  frame.slot_34 = (u32) ((__UINTPTR_TYPE__) scan_ptr);
  if ((0x7fffffff - ((s32) ((__INTPTR_TYPE__) scan_ptr))) < ((u32) ((__UINTPTR_TYPE__) value3)))
  {
    FUN_00356ddc(gen_str_0049dabc);
  }
  aux_ptr = (void *) frame.slot_30;
  if (value3 <= scan_ptr)
  {
    aux_ptr = &frame.slot_34;
  }
  temp_ptr = scan_ptr + (*aux_ptr);
  offset_ptr = (void *) ((__INTPTR_TYPE__) (-2));
  if (scan_ptr <= temp_ptr)
  {
    offset = 0;
    offset_ptr = 0;
    if (temp_ptr == 0)
      goto label_1;
    offset_ptr = (void *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) temp_ptr)) * 2));
  }
  offset = FUN_73c9_00331da0(offset_ptr);
  call_ptr = (void *) GT_LOAD_P(void, object->voidptr_0);
  label_1:
  position_ptr = (void *) FUN_00388fa8(call_ptr, value2, offset, &frame.slot_3d);

  FUN_fix61c1ca_003d9b70(position_ptr, ((u32 *) frame.slot_30)[0], object4, &frame.slot_3e);
  position_ptr = (void *) FUN_9ca3_00388fa8(value2, GT_LOAD_P(void, object->voidptr_4), (((u32 *) frame.slot_30)[0] * 2) + position_ptr, &frame.slot_3f);
  FUN_003d97b8(object->s32_0, (void *) ((__INTPTR_TYPE__) object->s32_4), &frame.slot_40);
  if (object->s32_0 != 0)
  {
    FUN_5ca4_00331254(object->s32_0);
  }
  GT_STORE_P(object->ptr_8 , (void *) (offset + offset_ptr));
  GT_STORE_P(object->ptr_4 , (void *) position_ptr);
  object->s32_0 = offset;
  return;
}
