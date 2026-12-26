/* GT PSP EBOOT 0x003868a8 - leaf helper */
#include "p2r9g_b14_00.h"
void p2r9g_p2r9g_b14_00_003868a8(Arg0Object_514fe2 *object, Arg1Object_31e67e *object2, s8 value3)
{
  Frame_003868a8 frame;
  void *aux_ptr;
  void *temp_ptr;
  LocalView_p2r9g_b14_00_003868a8_ptr *object_ptr;
  void *call_ptr;
  u8 *data_ptr;
  void *work_ptr;
  s32 offset;
  void *cursor;
  offset = object2->s32_0;
  aux_ptr = (void *) ((__INTPTR_TYPE__) (((s32) ((u32) ((object2->s32_4 - offset) >> 3) * 0xaaaaaaabu))));
  if (aux_ptr != 0)
  {
    cursor = 0;
    work_ptr = aux_ptr;
    while (1)
    {
      work_ptr = ((u8 *) work_ptr) - 1;
      temp_ptr = cursor;
      if (value3 == '\0')
      {
        temp_ptr = work_ptr;
      }
      object_ptr = (LocalView_p2r9g_b14_00_003868a8_ptr *) ((__INTPTR_TYPE__) ((((s32) ((__INTPTR_TYPE__) temp_ptr)) * 0x18) + offset));
      data_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b14_00_NestedView_003868a8_1, object->ptr_0)->voidptr_14) + (((s32) ((__INTPTR_TYPE__) cursor)) * 4);
      FUN_00259ee8(frame.slot_40, offset, object_ptr->u32_0, object_ptr->u32_4);
      cursor = cursor + 1;
      if (((void *) data_ptr) != frame.slot_40)
      {
        FUN_00257ad8(data_ptr, frame.slot_40[0]);
      }
      FUN_002579ec(frame.slot_40);
      if (aux_ptr <= cursor)
        break;
      offset = object2->s32_0;
    }

  }
  return;
}
