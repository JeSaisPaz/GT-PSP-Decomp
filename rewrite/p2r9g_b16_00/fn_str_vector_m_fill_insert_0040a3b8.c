/* GT PSP EBOOT 0x0040a3b8 - leaf helper */
#include "p2r9g_b16_00.h"
void fn_str_vector_m_fill_insert_0040a3b8(Arg0Object_43a4df *object, s32 value2, void *value3, Arg3Object_9d3597 *value4)
{
  Frame_0040a3b8 frame;
  u32 *aux_ptr;
  void *temp_ptr;
  void *cursor;
  void *scan_ptr;
  void *call_ptr;
  u32 *data_ptr;
  u32 *work_ptr;
  void *walk_ptr;
  void *state_ptr;
  GT_STORE_P(((GT_PTR32(void) *) frame.slot_40)[0], (void *) value3);
  if (value3 != 0)
  {
    if (((u32) ((GT_LOAD_P(u8, object->ptr_8) - ((u8 *) GT_LOAD_P(void, object->voidptr_4))) >> 5)) < ((u32) ((__UINTPTR_TYPE__) value3)))
    {
      scan_ptr = (void *) ((__INTPTR_TYPE__) ((((s32) ((__INTPTR_TYPE__) object->s32_4)) - object->s32_0) >> 5));
      GT_STORE_P(((GT_PTR32(void) *) frame.slot_68)[0], (void *) scan_ptr);
      if ((0x7ffffff - ((s32) ((__INTPTR_TYPE__) scan_ptr))) < ((u32) ((__UINTPTR_TYPE__) value3)))
      {
        FUN_00356ddc(gen_str_004a4644);
      }
      aux_ptr = (void *) frame.slot_40;
      if (value3 <= scan_ptr)
      {
        aux_ptr = (void *) frame.slot_68;
      }
      call_ptr = (void *) ((__INTPTR_TYPE__) (-0x20));
      if (scan_ptr <= (scan_ptr + (*aux_ptr)))
      {
        call_ptr = (void *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) (scan_ptr + (*aux_ptr)))) * 0x20));
      }
      state_ptr = (void *) fn_str_pdi_ablock_00331840(0x10, call_ptr);
      cursor = (void *) FUN_00409880(object->s32_0, value2, state_ptr, &frame.slot_6d);
      FUN_fix61c1ca_004098f8(cursor, ((u32 *) frame.slot_40)[0], value4, &frame.slot_6e);
      cursor = (void *) FUN_8470_00409880(value2, (void *) ((__INTPTR_TYPE__) object->s32_4), (((u32 *) frame.slot_40)[0] * 0x20) + cursor, &frame.slot_6f);
      FUN_003e1888(object->s32_0, (void *) ((__INTPTR_TYPE__) object->s32_4), &frame.slot_70);
      if (object->s32_0 != 0)
      {
        FUN_af41_00331254(*((u32 *) (((void *) object) + 0x0)));
      }
      GT_STORE_P(object->ptr_8 , (void *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) state_ptr) + (u32) (__UINTPTR_TYPE__) call_ptr))));
      GT_STORE_P(object->ptr_4 , (void *) cursor);
      GT_STORE_P(object->ptr_0 , (void *) state_ptr);
    }
    else
    {
      FUN_6c6e_0016018c(frame.slot_60, value4);
      call_ptr = (void *) GT_LOAD_P(void, object->voidptr_4);
      frame.slot_50 = value4->u32_10;
      scan_ptr = (void *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) ((void *) (((u8 *) call_ptr) - value2)))) >> 5));
      if (((u32 *) frame.slot_40)[0] < ((u32) ((__UINTPTR_TYPE__) scan_ptr)))
      {
        FUN_004099e0((void *) (((u8 *) call_ptr) + ((s32) (((u32 *) frame.slot_40)[0] * (-0x20)))), call_ptr, call_ptr, frame.slot_6a);
        temp_ptr = ((u8 *) call_ptr) + ((s32) (((u32 *) frame.slot_40)[0] * (-0x20)));
        cursor = (void *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) ((void *) (((u8 *) temp_ptr) - value2)))) >> 5));
        GT_STORE_P(object->ptr_4 , (void *) (GT_LOAD_P(void, object->voidptr_4) + (((u32 *) frame.slot_40)[0] * 0x20)));
        if (cursor != 0)
        {
          work_ptr = (void *) (((u8 *) call_ptr) + (-0x10));
          walk_ptr = 0;
          data_ptr = (void *) (((u8 *) temp_ptr) + (-0x10));
          do
          {
            call_ptr = ((u8 *) call_ptr) + (-0x20);
            temp_ptr = ((u8 *) temp_ptr) + (-0x20);
            if (call_ptr != temp_ptr)
            {
              FUN_001601c4(call_ptr, temp_ptr);
              *work_ptr = *data_ptr;
            }
            walk_ptr = walk_ptr + 1;
            data_ptr = (u32 *) (((u8 *) data_ptr) + (-32));
            work_ptr = (u32 *) (((u8 *) work_ptr) + (-32));
          }
          while (cursor != walk_ptr);
        }
        FUN_00409b4c(value2, value2 + (((u32 *) frame.slot_40)[0] * 0x20), frame.slot_60);
      }
      else
      {
        FUN_003e2028(call_ptr, ((u32 *) frame.slot_40)[0] - ((s32) ((__INTPTR_TYPE__) scan_ptr)), frame.slot_60, &frame.slot_6b);
        temp_ptr = ((u8 *) GT_LOAD_P(void, object->voidptr_4)) + (((s32) (((u32 *) frame.slot_40)[0] - ((s32) ((__INTPTR_TYPE__) scan_ptr)))) * 0x20);
        GT_STORE_P(object->ptr_4 , (void *) temp_ptr);
        FUN_00409968(value2, call_ptr, temp_ptr, &frame.slot_6c);
        GT_STORE_P(object->ptr_4 , gt_ptr_from_u32(gt_u32_from_ptr(GT_LOAD_P(void, object->voidptr_4)) + (u32) (((s32) ((__INTPTR_TYPE__) scan_ptr)) * 0x20)));
        FUN_f34c_00409b4c(value2, call_ptr, frame.slot_60);
      }
    }
  }
  return;
}
