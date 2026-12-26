/* GT PSP EBOOT 0x00386b38 - leaf helper */
#include "p2r9g_b14_00.h"
void fn_str_vector_m_fill_insert_00386b38(Arg0Object_43a4df *object, void *value2, void *value3, u16 *object4)
{
  Frame_00386b38 frame = {0}; /* EBOOT leaves this stack frame unwritten; 0 matches the allowed deterministic choice. */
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
    if (((u32) ((GT_LOAD_P(u8, object->ptr_8) - ((u8 *) temp_ptr)) >> 1)) < ((u32) ((__UINTPTR_TYPE__) value3)))
    {
      walk_ptr = (void *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) ((void *) ((__INTPTR_TYPE__) (((u8 *) temp_ptr) - ((u8 *) GT_LOAD_P(void, object->voidptr_0))))))) >> 1));
      GT_STORE_P(((GT_PTR32(void) *) frame.slot_38)[0], (void *) walk_ptr);
      if ((0x7fffffff - ((s32) ((__INTPTR_TYPE__) walk_ptr))) < ((u32) ((__UINTPTR_TYPE__) value3)))
      {
        FUN_1eba_00356ddc(gen_str_00495680);
      }
      aux_ptr = (void *) frame.slot_30;
      if (value3 <= walk_ptr)
      {
        aux_ptr = (void *) frame.slot_38;
      }
      temp_ptr = (void *) ((__INTPTR_TYPE__) (-2));
      if (walk_ptr <= (walk_ptr + (*aux_ptr)))
      {
        temp_ptr = (void *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) (walk_ptr + (*aux_ptr)))) * 2));
      }
      cursor = (void *) FUN_00257c20(temp_ptr, 4);
      scan_ptr = (void *) FUN_003867f8(GT_LOAD_P(void, object->voidptr_0), value2, cursor, &frame.slot_3d);
      FUN_fix61c1ca_003867d0(scan_ptr, ((u32 *) frame.slot_30)[0], object4, &frame.slot_3e);
      scan_ptr = (void *) FUN_003867f8(value2, GT_LOAD_P(void, object->voidptr_4), (((u32 *) frame.slot_30)[0] * 2) + scan_ptr, &frame.slot_3f);
      FUN_00386644((void *) ((__INTPTR_TYPE__) object->s32_0), (void *) ((__INTPTR_TYPE__) object->s32_4), &frame.slot_40);
      offset = object->s32_0;
      if (offset != 0)
      {
        thunk_FUN_00331254(offset, (((u32) ((__UINTPTR_TYPE__) (GT_LOAD_P(u8, object->ptr_8) - offset))) >> 1) << 1, 4);
      }
      GT_STORE_P(object->ptr_8 , (void *) (((u32) ((__UINTPTR_TYPE__) temp_ptr)) + cursor));
      GT_STORE_P(object->ptr_4 , (void *) scan_ptr);
      GT_STORE_P(object->ptr_0 , (void *) cursor);
    }
    else
    {
      walk_ptr = (void *) ((__INTPTR_TYPE__) ((((u8 *) temp_ptr) - value2_bytes) >> 1));
      ((u32 *) frame.slot_38)[0] = (((u32) ((u16) ((u32) GenLoadLE(&((u32 *) frame.slot_38)[0], 2, 2)))) << 16) | ((u16) (*object4));
      if (value3 < walk_ptr)
      {
        FUN_003866ac((void *) (((u8 *) temp_ptr) + (((s32) ((__INTPTR_TYPE__) value3)) * (-2))), temp_ptr, temp_ptr, frame.slot_3a);
        GT_STORE_P(object->ptr_4 , (void *) (GT_LOAD_P(void, object->voidptr_4) + (((u32 *) frame.slot_30)[0] * 2)));
        FUN_6c6e_00375bac((void *) (((u8 *) temp_ptr) - (((((u8 *) temp_ptr) + ((s32) (((u32 *) frame.slot_30)[0] * (-2)))) - value2_bytes) & 0xfffffffe)), value2, (((((u8 *) temp_ptr) + ((s32) (((u32 *) frame.slot_30)[0] * (-2)))) - value2_bytes) & 0xfffffffe));
        FUN_003866d8(value2, (void *) (value2_bytes + (((u32 *) frame.slot_30)[0] * 2)), frame.slot_38);
      }
      else
      {
        FUN_00386684(temp_ptr, ((u8 *) value3) - ((u8 *) walk_ptr), frame.slot_38, &frame.slot_3b);
        cursor = GT_LOAD_P(void, object->voidptr_4) + (((s32) (((u32 *) frame.slot_30)[0] - ((s32) ((__INTPTR_TYPE__) walk_ptr)))) * 2);
        GT_STORE_P(object->ptr_4 , (void *) cursor);
        FUN_003866fc(value2, temp_ptr, cursor, &frame.slot_3c);
        GT_STORE_P(object->ptr_4 , gt_ptr_from_u32(gt_u32_from_ptr(GT_LOAD_P(void, object->voidptr_4)) + (u32) (((s32) ((__INTPTR_TYPE__) walk_ptr)) * 2)));
        FUN_003866d8(value2, temp_ptr, frame.slot_38);
      }
    }
  }
  return;
}
