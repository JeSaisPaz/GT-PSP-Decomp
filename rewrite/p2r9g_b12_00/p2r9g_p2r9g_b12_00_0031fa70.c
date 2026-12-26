/* GT PSP EBOOT 0x0031fa70 - leaf helper */
#include "p2r9g_b12_00.h"
Arg0Object_955a35 *p2r9g_p2r9g_b12_00_0031fa70(Arg0Object_955a35 *object, void *value2)
{
  void *aux_ptr;
  s8 *temp_ptr;
  void *call_ptr;
  void *data_ptr;
  s32 *work_ptr;
  void *cursor;
  u8 *state_ptr;
  s32 offset;
  void *scan_ptr;
  cursor = ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) GT_LOAD_P(void, object->voidptr_0)) + (u32) (__UINTPTR_TYPE__) (GT_LOAD_P(void, object->voidptr_8))));
  scan_ptr = ((u8 *) GT_LOAD_P(void, object->voidptr_4)) - object->s32_8;
  if ((cursor == 0) || (scan_ptr == 0))
  {
    return object;
  }
  scan_ptr = scan_ptr + (-1);
  temp_ptr = (void *) FUN_0031f778(value2);
  offset = FUN_00331f60(cursor);
  state_ptr = cursor + offset;
  if (((*temp_ptr) != '\0') && (0 < ((s32) (__INTPTR_TYPE__) scan_ptr)))
  {
    while (1)
    {
      call_ptr = (void *) FUN_0031f7a0(temp_ptr);
      cursor = scan_ptr + (-1);
      data_ptr = (void *) ((__INTPTR_TYPE__) (((u8 *) call_ptr) - ((u8 *) temp_ptr)));
      if (data_ptr == 0)
        break;
      *state_ptr = 0x2f;
      scan_ptr = 0;
      if (((s32) (__INTPTR_TYPE__) data_ptr) < ((s32) (__INTPTR_TYPE__) cursor))
      {
        scan_ptr = (void *) ((__INTPTR_TYPE__) (((u8 *) cursor) - ((u8 *) data_ptr)));
        cursor = data_ptr;
      }
      FUN_56d0_00378830(state_ptr + 1, temp_ptr, cursor);
      temp_ptr = (void *) FUN_0031f778(call_ptr);
      state_ptr = gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) (state_ptr + 1) + (u32) (__UINTPTR_TYPE__) cursor);
      if (((*temp_ptr) == '\0') || (((s32) ((__INTPTR_TYPE__) scan_ptr)) < 1))
        break;
    }

  }
  *state_ptr = 0;
  work_ptr = (void *) FUN_91c7_00318b80(object);
  return (void *) work_ptr;
}
