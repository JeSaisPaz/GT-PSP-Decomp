/* GT PSP EBOOT 0x004212fc - leaf helper */
#include "p2r9g_b16_00.h"
Arg0Object_1aab75 *p2r9g_p2r9g_b16_00_004212fc(Arg0Object_1aab75 *object, Arg1Object_94781d *object2)
{
  Frame_004212fc frame;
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
    state = (call_ptr - ((u8 *) temp_ptr)) >> 2;
    if (((u32) ((GT_LOAD_P(u8, object->ptr_8) - ((u8 *) aux_ptr)) >> 2)) < state)
    {
      cursor = (u8 *) ((__INTPTR_TYPE__) (state * 4));
      aux_ptr = (void *) FUN_9d48_00257c20(cursor, 4);
      FUN_004210a0(temp_ptr, call_ptr, aux_ptr, &frame.slot_30);
      FUN_00420f04(object->s32_0, (void *) ((__INTPTR_TYPE__) object->s32_4), frame.slot_2d);
      temp_ptr = (void *) GT_LOAD_P(void, object->voidptr_0);
      if (temp_ptr != 0)
      {
        thunk_FUN_2d65_00257c54(temp_ptr, ((GT_LOAD_P(u8, object->ptr_8) - ((u8 *) temp_ptr)) >> 2) << 2, 4);
      }
      GT_STORE_P(object->ptr_8 , (void *) (((u32) ((__UINTPTR_TYPE__) aux_ptr)) + cursor));
      GT_STORE_P(object->ptr_0 , (void *) aux_ptr);
    }
    else
    {
      cursor = (void *) GT_LOAD_P(void, object->voidptr_4);
      offset = (cursor - ((u8 *) aux_ptr)) >> 2;
      if (offset < state)
      {
        if (0 < ((s32) offset))
        {
          delta = 0;
          do
          {
            delta = delta + 1;
            FUN_0026623c(aux_ptr, temp_ptr);
            temp_ptr = ((u8 *) temp_ptr) + 4;
            aux_ptr = ((u8 *) aux_ptr) + 4;
          }
          while (offset != delta);
          temp_ptr = (void *) GT_LOAD_P(void, object2->voidptr_0);
          call_ptr = (void *) GT_LOAD_P(void, object2->voidptr_4);
          aux_ptr = (void *) GT_LOAD_P(void, object->voidptr_0);
          cursor = (void *) GT_LOAD_P(void, object->voidptr_4);
        }
        FUN_004210a0((void *) (((u8 *) temp_ptr) + ((cursor - ((u8 *) aux_ptr)) & 0xfffffffcU)), call_ptr, cursor, &frame.slot_2f);
        cursor = (u8 *) ((__INTPTR_TYPE__) (state << 2));
      }
      else
      {
        if (0 < ((s32) state))
        {
          offset = 0;
          do
          {
            offset = offset + 1;
            FUN_0026623c(aux_ptr, temp_ptr);
            temp_ptr = ((u8 *) temp_ptr) + 4;
            aux_ptr = ((u8 *) aux_ptr) + 4;
          }
          while (state != offset);
          cursor = (void *) GT_LOAD_P(void, object->voidptr_4);
        }
        FUN_00420f98(aux_ptr, cursor, &frame.slot_2e);
        cursor = (u8 *) ((__INTPTR_TYPE__) (state << 2));
      }
    }
    GT_STORE_P(object->ptr_4 , (void *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) GT_LOAD_P(void, object->voidptr_0)) + (u32) (__UINTPTR_TYPE__) cursor))));
  }
  return object;
}
