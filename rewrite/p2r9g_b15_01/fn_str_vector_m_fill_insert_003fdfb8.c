/* GT PSP EBOOT 0x003fdfb8 - leaf helper */
#include "p2r9g_b15_01.h"
void fn_str_vector_m_fill_insert_003fdfb8(Arg0Object_43a4df *object, void *value2, void *value3, u8 *object4)
{
  Frame_003fdfb8 frame = {0}; /* EBOOT leaves this stack frame unwritten; 0 matches the allowed deterministic choice. */
  u32 *aux_ptr;
  void *temp_ptr;
  void *cursor;
  s32 offset;
  void *scan_ptr;
  void *call_ptr;
  u8 *value3_bytes = (u8 *) value3;
  u8 *value2_bytes = (u8 *) value2;
  GT_STORE_P(((GT_PTR32(void) *) frame.slot_30)[0], (void *) value3);
  if (value3 != 0)
  {
    call_ptr = (void *) GT_LOAD_P(void, object->voidptr_4);
    if (((void *) ((__INTPTR_TYPE__) (GT_LOAD_P(u8, object->ptr_8) - ((u8 *) call_ptr)))) < ((void *) value3_bytes))
    {
      scan_ptr = ((u8 *) call_ptr) - object->s32_0;
      GT_STORE_P(((GT_PTR32(void) *) frame.slot_38)[0], (void *) scan_ptr);
      if ((~((u32) ((__UINTPTR_TYPE__) scan_ptr))) < ((u32) ((__UINTPTR_TYPE__) value3)))
      {
        FUN_00356ddc(gen_str_004a2734);
      }
      aux_ptr = (void *) frame.slot_30;
      if (value3 <= scan_ptr)
      {
        aux_ptr = (void *) frame.slot_38;
      }
      cursor = scan_ptr + (*aux_ptr);
      if (cursor < scan_ptr)
      {
        cursor = (void *) ((__INTPTR_TYPE__) 0xffffffff);
      }
      call_ptr = (void *) FUN_9d48_00257c20(cursor, 4);
      temp_ptr = (void *) FUN_fixc622da_003fdea4(GT_LOAD_P(void, object->voidptr_0), value2, call_ptr, &frame.slot_3d);
      FUN_fix61c1ca_003fde78(temp_ptr, ((u32 *) frame.slot_30)[0], object4, &frame.slot_3e);
      temp_ptr = (void *) FUN_9ca3_fixb2b406_003fdea4(value2, GT_LOAD_P(void, object->voidptr_4), ((u8 *) temp_ptr) + ((u32) ((u32 *) frame.slot_30)[0]), &frame.slot_3f);
      FUN_003fdf00(object->s32_0, (void *) ((__INTPTR_TYPE__) object->s32_4), &frame.slot_40);
      offset = object->s32_0;
      if (offset != 0)
      {
        thunk_FUN_00331254(offset, GT_LOAD_P(u8, object->ptr_8) - offset, 4);
      }
      GT_STORE_P(object->ptr_8 , (void *) (((u32) ((__UINTPTR_TYPE__) call_ptr)) + cursor));
      GT_STORE_P(object->ptr_4 , (void *) temp_ptr);
      GT_STORE_P(object->ptr_0 , (void *) call_ptr);
    }
    else
    {
      scan_ptr = (void *) ((__INTPTR_TYPE__) (((u8 *) call_ptr) - value2_bytes));
      ((u32 *) frame.slot_38)[0] = (((u32) (((u32) GenLoadLE(&((u32 *) frame.slot_38)[0], 1, 3)) & 16777215)) << 8) | (((u32) (*object4)) & 255);
      if (value3 < scan_ptr)
      {
        FUN_fix3acfb9_003fdf20(((u8 *) call_ptr) - value3_bytes, call_ptr, call_ptr, frame.slot_3a);
        GT_STORE_P(object->ptr_4 , (void *) (((u8 *) GT_LOAD_P(void, object->voidptr_4)) + ((u32) ((u32 *) frame.slot_30)[0])));
        FUN_00375bac((void *) (value2_bytes + ((u32 *) frame.slot_30)[0]), value2, (u32) ((((u8 *) call_ptr) - ((u32 *) frame.slot_30)[0]) - value2_bytes));
        FUN_003fdedc(value2, (void *) (value2_bytes + ((u32 *) frame.slot_30)[0]), frame.slot_38);
      }
      else
      {
        FUN_003fdf54(call_ptr, value3_bytes - ((u8 *) scan_ptr), frame.slot_38, &frame.slot_3b);
        temp_ptr = gt_ptr_from_u32(gt_u32_from_ptr(GT_LOAD_P(void, object->voidptr_4)) + (u32) ((s32) (((u32 *) frame.slot_30)[0] - ((s32) ((__INTPTR_TYPE__) scan_ptr)))));
        GT_STORE_P(object->ptr_4 , (void *) temp_ptr);
        FUN_003fdf80(value2, call_ptr, temp_ptr, &frame.slot_3c);
        GT_STORE_P(object->ptr_4 , (void *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) GT_LOAD_P(void, object->voidptr_4)) + (u32) (__UINTPTR_TYPE__) scan_ptr))));
        FUN_003fdedc(value2, call_ptr, frame.slot_38);
      }
    }
  }
  return;
}
