/* GT PSP EBOOT 0x004030fc - leaf helper */
#include "p2r9g_b16_00.h"
Arg0Object_1aab75 *p2r9g_p2r9g_b16_00_004030fc(Arg0Object_1aab75 *object, Arg1Object_94781d *object2)
{
  Frame_004030fc frame;
  u32 offset;
  void *aux_ptr;
  u8 *cursor;
  void *temp_ptr;
  u8 *call_ptr;
  u32 delta;
  u32 state;
  if (((void *) object2) != object)
  {
    call_ptr = (void *) GT_LOAD_P(void, object2->voidptr_4);
    temp_ptr = (void *) GT_LOAD_P(void, object2->voidptr_0);
    aux_ptr = (void *) GT_LOAD_P(void, object->voidptr_0);
    state = (call_ptr - ((u8 *) temp_ptr)) >> 4;
    if (((u32) ((GT_LOAD_P(u8, object->ptr_8) - ((u8 *) aux_ptr)) >> 4)) < state)
    {
      cursor = (u8 *) ((__INTPTR_TYPE__) (state * 0x10));
      aux_ptr = (void *) fn_str_pdi_ablock_00331840(0x10, cursor);
      FUN_0040272c(temp_ptr, call_ptr, aux_ptr, &frame.slot_30);
      FUN_00402684(object->s32_0, (void *) ((__INTPTR_TYPE__) object->s32_4), frame.slot_2d);
      if (object->s32_0 != 0)
      {
        FUN_00331254(object->s32_0);
      }
      GT_STORE_P(object->ptr_8 , (void *) (((u32) ((__UINTPTR_TYPE__) aux_ptr)) + cursor));
      GT_STORE_P(object->ptr_0 , (void *) aux_ptr);
    }
    else
    {
      cursor = (void *) GT_LOAD_P(void, object->voidptr_4);
      offset = (cursor - ((u8 *) aux_ptr)) >> 4;
      if (offset < state)
      {
        if (0 < ((s32) offset))
        {
          delta = 0;
          do
          {
            delta = delta + 1;
            FUN_001601c4(aux_ptr, temp_ptr);
            temp_ptr = ((u8 *) temp_ptr) + 0x10;
            aux_ptr = ((u8 *) aux_ptr) + 0x10;
          }
          while (offset != delta);
          temp_ptr = (void *) GT_LOAD_P(void, object2->voidptr_0);
          call_ptr = (void *) GT_LOAD_P(void, object2->voidptr_4);
          aux_ptr = (void *) GT_LOAD_P(void, object->voidptr_0);
          cursor = (void *) GT_LOAD_P(void, object->voidptr_4);
        }
        FUN_0040272c((void *) (((u8 *) temp_ptr) + ((cursor - ((u8 *) aux_ptr)) & 0xfffffff0U)), call_ptr, cursor, &frame.slot_2f);
        cursor = (u8 *) ((__INTPTR_TYPE__) (state << 4));
      }
      else
      {
        if (0 < ((s32) state))
        {
          offset = 0;
          do
          {
            offset = offset + 1;
            FUN_001601c4(aux_ptr, temp_ptr);
            temp_ptr = ((u8 *) temp_ptr) + 0x10;
            aux_ptr = ((u8 *) aux_ptr) + 0x10;
          }
          while (state != offset);
          cursor = (void *) GT_LOAD_P(void, object->voidptr_4);
        }
        FUN_00402560(aux_ptr, cursor, &frame.slot_2e);
        cursor = (u8 *) ((__INTPTR_TYPE__) (state << 4));
      }
    }
    GT_STORE_P(object->ptr_4 , (void *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) GT_LOAD_P(void, object->voidptr_0)) + (u32) (__UINTPTR_TYPE__) cursor))));
  }
  return object;
}
