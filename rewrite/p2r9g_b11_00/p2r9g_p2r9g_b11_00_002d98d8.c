/* GT PSP EBOOT 0x002d98d8 - leaf helper */
#include "p2r9g_b11_00.h"
void p2r9g_p2r9g_b11_00_002d98d8(s32 value, s8 *object2, u32 *object3)
{
  s8 state;
  LocalView_p2r9g_b11_00_002d98d8_tmp *object_ptr;
  void *aux_ptr;
  s32 status;
  s8 *temp_ptr;
  s32 offset;
  void *cursor;
  *object3 = 0;
  if ((value < 0) || (object2 == 0))
  {
    return;
  }
  object_ptr = (void *) fn_sgxres_9ec7_002d7278(value, 0);
  if (object_ptr == 0)
  {
    return;
  }
  cursor = (void *) GT_LOAD_P(void, object_ptr->voidptr_3c);
  if (cursor == 0)
  {
    return;
  }
  if (((s32) (__INTPTR_TYPE__) ((void *) object2)) < ((s32) (__INTPTR_TYPE__) cursor))
  {
    status = object_ptr->s32_40;
  }
  else
  {
    if (((s32) ((__INTPTR_TYPE__) object2)) < object_ptr->s32_4c)
    {
      cursor = (void *) GT_LOAD_P(void, object_ptr->voidptr_44);
      goto label_1;
    }
    status = object_ptr->s32_40;
  }
  offset = 0;
  temp_ptr = object2;
  if (0 < status)
  {
    while (1)
    {
      cursor = GT_LOAD_P(void, *((GT_PTR32(void) *) (((offset * 8) + cursor) + 0xc)));
      temp_ptr = (void *) gen_arrs8_0048ce14;
      if (cursor != 0)
      {
        temp_ptr = ((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(void, object_ptr->voidptr_14))) + cursor;
      }
      cursor = (void *) FUN_cbb1_00331fd8(temp_ptr, object2);
      status = object_ptr->s32_40;
      if (cursor == 0)
        break;
      offset = offset + 1;
      if (status <= offset)
      {
        return;
      }
      cursor = (void *) GT_LOAD_P(void, object_ptr->voidptr_3c);
    }

  }
  if (status <= offset)
  {
    return;
  }
  cursor = (void *) GT_LOAD_P(void, object_ptr->voidptr_44);
  object2 = temp_ptr;
  label_1:
  if (cursor == 0)
  {
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002d98d8_tmp, object_ptr->ptr_48);
  }
  else
  {
    state = *object2;
    while (state != '\0')
    {
      object2 = (void *) (((u8 *) object2) + 1);
      state = *object2;
    }

    FUN_002d9be8(object3, (s8 *) (((u8 *) object2) + 1));
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002d98d8_tmp, object_ptr->ptr_48);
  }

  if (object_ptr != 0)
  {
    FUN_888e_002d9be8(object3, (u8 *) object_ptr);
  }
  return;
}
