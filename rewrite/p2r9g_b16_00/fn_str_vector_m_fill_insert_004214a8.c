/* GT PSP EBOOT 0x004214a8 - leaf helper */
#include "p2r9g_b16_00.h"
void fn_str_vector_m_fill_insert_004214a8(Arg0Object_43a4df *object, s32 value2, void *value3, void *value4)
{
  Frame_004214a8 frame;
  u32 *aux_ptr;
  void *temp_ptr;
  void *cursor;
  void *scan_ptr;
  void *walk_ptr;
  void *call_ptr;
  void *data_ptr;
  GT_STORE_P(((GT_PTR32(void) *) frame.slot_30)[0], (void *) value3);
  if (value3 != 0)
  {
    if (((u32) ((GT_LOAD_P(u8, object->ptr_8) - ((u8 *) GT_LOAD_P(void, object->voidptr_4))) >> 2)) < ((u32) ((__UINTPTR_TYPE__) value3)))
    {
      walk_ptr = (void *) ((__INTPTR_TYPE__) ((((s32) ((__INTPTR_TYPE__) object->s32_4)) - object->s32_0) >> 2));
      frame.slot_34 = (u32) ((__UINTPTR_TYPE__) walk_ptr);
      if ((0x3fffffff - ((s32) ((__INTPTR_TYPE__) walk_ptr))) < ((u32) ((__UINTPTR_TYPE__) value3)))
      {
        FUN_00356ddc(gen_str_004acdd4);
      }
      aux_ptr = (void *) frame.slot_30;
      if (value3 <= walk_ptr)
      {
        aux_ptr = &frame.slot_34;
      }
      call_ptr = (void *) ((__INTPTR_TYPE__) (-4));
      if (walk_ptr <= (walk_ptr + (*aux_ptr)))
      {
        call_ptr = (void *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) (walk_ptr + (*aux_ptr)))) * 4));
      }
      data_ptr = (void *) FUN_9d48_00257c20(call_ptr, 4);
      cursor = (void *) FUN_00421298(object->s32_0, value2, data_ptr, &frame.slot_3d);
      FUN_fix61c1ca_00421104(cursor, ((u32 *) frame.slot_30)[0], value4, &frame.slot_3e);
      cursor = (void *) FUN_8470_00421298(value2, (void *) ((__INTPTR_TYPE__) object->s32_4), (((u32 *) frame.slot_30)[0] * 4) + cursor, &frame.slot_3f);
      FUN_00420f04(object->s32_0, (void *) ((__INTPTR_TYPE__) object->s32_4), &frame.slot_40);
      scan_ptr = (void *) GT_LOAD_P(void, object->voidptr_0);
      if (scan_ptr != 0)
      {
        thunk_FUN_2d65_00257c54(scan_ptr, (((u32) ((__UINTPTR_TYPE__) ((void *) ((__INTPTR_TYPE__) (GT_LOAD_P(u8, object->ptr_8) - ((u8 *) scan_ptr)))))) >> 2) << 2, 4);
      }
      GT_STORE_P(object->ptr_8 , (void *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) data_ptr) + (u32) (__UINTPTR_TYPE__) call_ptr))));
      GT_STORE_P(object->ptr_4 , (void *) cursor);
      GT_STORE_P(object->ptr_0 , (void *) data_ptr);
    }
    else
    {
      FUN_0026572c(frame.slot_38, value4);
      call_ptr = (void *) GT_LOAD_P(void, object->voidptr_4);
      walk_ptr = (void *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) ((void *) (((u8 *) call_ptr) - value2)))) >> 2));
      if (((u32 *) frame.slot_30)[0] < ((u32) ((__UINTPTR_TYPE__) walk_ptr)))
      {
        FUN_00421238((void *) (((u8 *) call_ptr) + ((s32) (((u32 *) frame.slot_30)[0] * (-4)))), call_ptr, call_ptr, frame.slot_3a);
        temp_ptr = ((u8 *) call_ptr) + ((s32) (((u32 *) frame.slot_30)[0] * (-4)));
        cursor = (void *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) ((void *) (((u8 *) temp_ptr) - value2)))) >> 2));
        GT_STORE_P(object->ptr_4 , (void *) (GT_LOAD_P(void, object->voidptr_4) + (((u32 *) frame.slot_30)[0] * 4)));
        if (cursor != 0)
        {
          scan_ptr = 0;
          do
          {
            call_ptr = ((u8 *) call_ptr) + (-4);
            temp_ptr = ((u8 *) temp_ptr) + (-4);
            scan_ptr = scan_ptr + 1;
            FUN_0026623c(call_ptr, temp_ptr);
          }
          while (cursor != scan_ptr);
        }
        FUN_00420f48(value2, value2 + (((u32 *) frame.slot_30)[0] * 4), frame.slot_38);
      }
      else
      {
        FUN_004211d0(call_ptr, ((u32 *) frame.slot_30)[0] - ((s32) ((__INTPTR_TYPE__) walk_ptr)), frame.slot_38, &frame.slot_3b);
        temp_ptr = ((u8 *) GT_LOAD_P(void, object->voidptr_4)) + (((s32) (((u32 *) frame.slot_30)[0] - ((s32) ((__INTPTR_TYPE__) walk_ptr)))) * 4);
        GT_STORE_P(object->ptr_4 , (void *) temp_ptr);
        FUN_0042116c(value2, call_ptr, temp_ptr, &frame.slot_3c);
        GT_STORE_P(object->ptr_4 , gt_ptr_from_u32(gt_u32_from_ptr(GT_LOAD_P(void, object->voidptr_4)) + (u32) (((s32) ((__INTPTR_TYPE__) walk_ptr)) * 4)));
        FUN_f34c_00420f48(value2, call_ptr, frame.slot_38);
      }
      FUN_00265d68(frame.slot_38);
    }
  }
  return;
}
