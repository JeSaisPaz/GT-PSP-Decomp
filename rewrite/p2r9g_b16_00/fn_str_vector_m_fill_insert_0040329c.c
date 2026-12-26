/* GT PSP EBOOT 0x0040329c - leaf helper */
#include "p2r9g_b16_00.h"
void fn_str_vector_m_fill_insert_0040329c(Arg0Object_43a4df *object, s32 value2, void *value3, void *value4)
{
  Frame_0040329c frame;
  u32 *aux_ptr;
  void *temp_ptr;
  void *cursor;
  void *scan_ptr;
  void *call_ptr;
  void *walk_ptr;
  void *data_ptr;
  GT_STORE_P(((GT_PTR32(void) *) frame.slot_30)[0], (void *) value3);
  if (value3 != 0)
  {
    if (((u32) ((GT_LOAD_P(u8, object->ptr_8) - ((u8 *) GT_LOAD_P(void, object->voidptr_4))) >> 4)) < ((u32) ((__UINTPTR_TYPE__) value3)))
    {
      scan_ptr = (void *) ((__INTPTR_TYPE__) ((((s32) ((__INTPTR_TYPE__) object->s32_4)) - object->s32_0) >> 4));
      GT_STORE_P(((GT_PTR32(void) *) frame.slot_48)[0], (void *) scan_ptr);
      if ((0xfffffff - ((s32) ((__INTPTR_TYPE__) scan_ptr))) < ((u32) ((__UINTPTR_TYPE__) value3)))
      {
        FUN_00356ddc(gen_str_004a35d0);
      }
      aux_ptr = (void *) frame.slot_30;
      if (value3 <= scan_ptr)
      {
        aux_ptr = (void *) frame.slot_48;
      }
      call_ptr = (void *) ((__INTPTR_TYPE__) (-0x10));
      if (scan_ptr <= (scan_ptr + (*aux_ptr)))
      {
        call_ptr = (void *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) (scan_ptr + (*aux_ptr)))) * 0x10));
      }
      data_ptr = (void *) fn_str_pdi_ablock_00331840(0x10, call_ptr);
      cursor = (void *) FUN_00402790(object->s32_0, value2, data_ptr, &frame.slot_4d);
      FUN_fix61c1ca_004027f4(cursor, ((u32 *) frame.slot_30)[0], value4, &frame.slot_4e);
      cursor = (void *) FUN_8470_00402790(value2, (void *) ((__INTPTR_TYPE__) object->s32_4), (((u32 *) frame.slot_30)[0] * 0x10) + cursor, &frame.slot_4f);
      FUN_00402684(object->s32_0, (void *) ((__INTPTR_TYPE__) object->s32_4), &frame.slot_50);
      if (object->s32_0 != 0)
      {
        FUN_af41_00331254(*((u32 *) (((void *) object) + 0x0)));
      }
      GT_STORE_P(object->ptr_8 , (void *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) data_ptr) + (u32) (__UINTPTR_TYPE__) call_ptr))));
      GT_STORE_P(object->ptr_4 , (void *) cursor);
      GT_STORE_P(object->ptr_0 , (void *) data_ptr);
    }
    else
    {
      FUN_0016018c(frame.slot_40, value4);
      call_ptr = (void *) GT_LOAD_P(void, object->voidptr_4);
      scan_ptr = (void *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) ((void *) (((u8 *) call_ptr) - value2)))) >> 4));
      if (((u32 *) frame.slot_30)[0] < ((u32) ((__UINTPTR_TYPE__) scan_ptr)))
      {
        FUN_00402694((void *) (((u8 *) call_ptr) + ((s32) (((u32 *) frame.slot_30)[0] * (-0x10)))), call_ptr, call_ptr, frame.slot_4a);
        temp_ptr = ((u8 *) call_ptr) + ((s32) (((u32 *) frame.slot_30)[0] * (-0x10)));
        cursor = (void *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) ((void *) (((u8 *) temp_ptr) - value2)))) >> 4));
        GT_STORE_P(object->ptr_4 , (void *) (GT_LOAD_P(void, object->voidptr_4) + (((u32 *) frame.slot_30)[0] * 0x10)));
        if (cursor != 0)
        {
          walk_ptr = 0;
          do
          {
            call_ptr = ((u8 *) call_ptr) + (-0x10);
            temp_ptr = ((u8 *) temp_ptr) + (-0x10);
            walk_ptr = walk_ptr + 1;
            FUN_001601c4(call_ptr, temp_ptr);
          }
          while (cursor != walk_ptr);
        }
        FUN_00402634(value2, value2 + (((u32 *) frame.slot_30)[0] * 0x10), frame.slot_40);
      }
      else
      {
        FUN_004028c0(call_ptr, ((u32 *) frame.slot_30)[0] - ((s32) ((__INTPTR_TYPE__) scan_ptr)), frame.slot_40, &frame.slot_4b);
        temp_ptr = ((u8 *) GT_LOAD_P(void, object->voidptr_4)) + (((s32) (((u32 *) frame.slot_30)[0] - ((s32) ((__INTPTR_TYPE__) scan_ptr)))) * 0x10);
        GT_STORE_P(object->ptr_4 , (void *) temp_ptr);
        FUN_0040285c(value2, call_ptr, temp_ptr, &frame.slot_4c);
        GT_STORE_P(object->ptr_4 , gt_ptr_from_u32(gt_u32_from_ptr(GT_LOAD_P(void, object->voidptr_4)) + (u32) (((s32) ((__INTPTR_TYPE__) scan_ptr)) * 0x10)));
        FUN_f34c_00402634(value2, call_ptr, frame.slot_40);
      }
    }
  }
  return;
}
