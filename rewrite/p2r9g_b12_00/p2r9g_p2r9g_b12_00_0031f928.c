/* GT PSP EBOOT 0x0031f928 - leaf helper */
#include "p2r9g_b12_00.h"
Arg0Object_e15977 *p2r9g_p2r9g_b12_00_0031f928(Arg0Object_e15977 *object, s8 *object2)
{
  u8 word;
  s8 *aux_ptr;
  void *temp_ptr;
  u32 *call_ptr;
  void *cursor;
  u8 *data_ptr;
  u8 *work_ptr;
  void *state_ptr;
  void *value_ptr;
  void *scan_ptr;
  data_ptr = (void *) GT_LOAD_P(void, object->voidptr_0);
  if ((data_ptr == 0) || ((object->u32_4 - object->u32_8) == 0))
  {
    return object;
  }
  scan_ptr = (((u8 *) GT_LOAD_P(void, object->voidptr_4)) - object->u32_8) + (-1);
  word = (*object2) == '/';
  aux_ptr = (void *) FUN_0031f778(object2);
  if ((*aux_ptr) == '\0')
  {
    *data_ptr = 0;
  }
  else
  {
    if (0 < ((s32) (__INTPTR_TYPE__) scan_ptr))
    {
      while (1)
      {
        temp_ptr = (void *) FUN_0031f7a0(aux_ptr);
        cursor = (void *) ((__INTPTR_TYPE__) (((u8 *) temp_ptr) - ((u8 *) aux_ptr)));
        if (cursor == 0)
          break;
        work_ptr = data_ptr;
        value_ptr = scan_ptr;
        if (word)
        {
          *data_ptr = 0x2f;
          value_ptr = scan_ptr + (-1);
          work_ptr = data_ptr + 1;
        }
        if (((s32) (__INTPTR_TYPE__) cursor) < ((s32) (__INTPTR_TYPE__) value_ptr))
        {
          scan_ptr = (void *) ((__INTPTR_TYPE__) (((u8 *) value_ptr) - ((u8 *) cursor)));
        }
        else
        {
          scan_ptr = 0;
          cursor = value_ptr;
        }
        data_ptr = ((u32) ((__UINTPTR_TYPE__) work_ptr)) + cursor;
        FUN_56d0_00378830(work_ptr, aux_ptr, cursor);
        aux_ptr = (void *) FUN_0031f778(temp_ptr);
        word = 1;
        if (((*aux_ptr) == '\0') || (((s32) ((__INTPTR_TYPE__) scan_ptr)) < 1))
          break;
      }

    }
    *data_ptr = 0;
  }
  call_ptr = (void *) FUN_91c7_00318b80(object);
  return (void *) call_ptr;
}
