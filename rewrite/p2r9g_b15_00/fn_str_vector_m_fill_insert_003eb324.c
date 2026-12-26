/* GT PSP EBOOT 0x003eb324 - leaf helper */
#include "p2r9g_b15_00.h"
void fn_str_vector_m_fill_insert_003eb324(Arg0Object_43a4df *object, void *value2, void *value3, u32 *object4)
{
  Frame_003eb324 frame;
  u32 *aux_ptr;
  void *cursor;
  void *scan_ptr;
  s32 offset;
  void *walk_ptr;
  void *temp_ptr;
  u8 *value2_bytes = (u8 *) value2;
  GT_STORE_P(((GT_PTR32(void) *) frame.slot_30)[0], (void *) value3);
  if (value3 != 0)
  {
    temp_ptr = (void *) GT_LOAD_P(void, object->voidptr_4);
    if (((u32) ((GT_LOAD_P(u8, object->ptr_8) - ((u8 *) temp_ptr)) >> 2)) < ((u32) ((__UINTPTR_TYPE__) value3)))
    {
      walk_ptr = (void *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) ((void *) ((__INTPTR_TYPE__) (((u8 *) temp_ptr) - ((u8 *) GT_LOAD_P(void, object->voidptr_0))))))) >> 2));
      GT_STORE_P(((GT_PTR32(void) *) frame.slot_38)[0], (void *) walk_ptr);
      if ((0x3fffffff - ((s32) ((__INTPTR_TYPE__) walk_ptr))) < ((u32) ((__UINTPTR_TYPE__) value3)))
      {
        FUN_00356ddc(gen_str_0049f870);
      }
      aux_ptr = (void *) frame.slot_30;
      if (value3 <= walk_ptr)
      {
        aux_ptr = (void *) frame.slot_38;
      }
      temp_ptr = (void *) ((__INTPTR_TYPE__) (-4));
      if (walk_ptr <= (walk_ptr + (*aux_ptr)))
      {
        temp_ptr = (void *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) (walk_ptr + (*aux_ptr)))) * 4));
      }
      cursor = (void *) FUN_9d48_00257c20(temp_ptr, 4);
      scan_ptr = (void *) FUN_003eb178(GT_LOAD_P(void, object->voidptr_0), value2, cursor, &frame.slot_3d);
      FUN_fix61c1ca_003eb150(scan_ptr, ((u32 *) frame.slot_30)[0], object4, &frame.slot_3e);
      scan_ptr = (void *) FUN_003eb178(value2, GT_LOAD_P(void, object->voidptr_4), (((u32 *) frame.slot_30)[0] * 4) + scan_ptr, &frame.slot_3f);
      FUN_003eaa84((void *) ((__INTPTR_TYPE__) object->s32_0), (void *) ((__INTPTR_TYPE__) object->s32_4), &frame.slot_40);
      offset = object->s32_0;
      if (offset != 0)
      {
        thunk_FUN_38c7_00331254(offset, (((u32) ((__UINTPTR_TYPE__) (GT_LOAD_P(u8, object->ptr_8) - offset))) >> 2) << 2, 4);
      }
      GT_STORE_P(object->ptr_8 , (void *) (((u32) ((__UINTPTR_TYPE__) temp_ptr)) + cursor));
      GT_STORE_P(object->ptr_4 , (void *) scan_ptr);
      GT_STORE_P(object->ptr_0 , (void *) cursor);
    }
    else
    {
      ((u32 *) frame.slot_38)[0] = *object4;
      walk_ptr = (void *) ((__INTPTR_TYPE__) ((((u8 *) temp_ptr) - value2_bytes) >> 2));
      if (value3 < walk_ptr)
      {
        FUN_003eb114((void *) (((u8 *) temp_ptr) + (((s32) ((__INTPTR_TYPE__) value3)) * (-4))), temp_ptr, temp_ptr, frame.slot_3a);
        GT_STORE_P(object->ptr_4 , (void *) (GT_LOAD_P(void, object->voidptr_4) + (((u32 *) frame.slot_30)[0] * 4)));
        FUN_00375bac((void *) (((u8 *) temp_ptr) - (((((u8 *) temp_ptr) + ((s32) (((u32 *) frame.slot_30)[0] * (-4)))) - value2_bytes) & 0xfffffffc)), value2, (u32) ((((((u8 *) temp_ptr) + ((s32) (((u32 *) frame.slot_30)[0] * (-4)))) - value2_bytes) & 0xfffffffc)));
        FUN_003eb068(value2, (void *) (value2_bytes + (((u32 *) frame.slot_30)[0] * 4)), frame.slot_38);
      }
      else
      {
        FUN_003eb0ec(temp_ptr, ((u8 *) value3) - ((u8 *) walk_ptr), frame.slot_38, &frame.slot_3b);
        cursor = GT_LOAD_P(void, object->voidptr_4) + (((s32) (((u32 *) frame.slot_30)[0] - ((s32) ((__INTPTR_TYPE__) walk_ptr)))) * 4);
        GT_STORE_P(object->ptr_4 , (void *) cursor);
        FUN_003eb0bc(value2, temp_ptr, cursor, &frame.slot_3c);
        GT_STORE_P(object->ptr_4 , gt_ptr_from_u32(gt_u32_from_ptr(GT_LOAD_P(void, object->voidptr_4)) + (u32) (((s32) ((__INTPTR_TYPE__) walk_ptr)) * 4)));
        FUN_003eb068(value2, temp_ptr, frame.slot_38);
      }
    }
  }
  return;
}
