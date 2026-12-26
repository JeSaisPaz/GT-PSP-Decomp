/* GT PSP EBOOT 0x00126698 - leaf helper */
#include "p2r9g_b04_00.h"
void p2r9g_p2r9g_b04_00_00126698(Arg0Object_0923f8 *object, Arg1Object_f8fe6f *object2)
{
  Frame_00126698 frame;
  void *aux_ptr;
  void *temp_ptr;
  u32 offset;
  void *cursor;
  offset = object2->u32_0;
  FUN_0012668c(frame.slot_3c);
  temp_ptr = (void *) GT_LOAD_P(void, object->voidptr_4);
  cursor = (void *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) ((void *) (((u8 *) temp_ptr) - object->s32_0)))) >> 4));
  if (offset < ((u32) ((__UINTPTR_TYPE__) cursor)))
  {
    FUN_003dba4c(object, (void *) (((u8 *) GT_LOAD_P(void, object->voidptr_0)) + (offset * 0x10)), temp_ptr);
  }
  else
  {
    fn_str_vector_m_fill_insert_fix75c3dc_003dbb84(object, temp_ptr, offset - ((s32) ((__INTPTR_TYPE__) cursor)), frame.slot_3c);
  }
  FUN_003d97d8(frame.slot_38, frame.slot_34, frame.slot_40);
  if (frame.slot_38 == 0)
  {
    cursor = (void *) GT_LOAD_P(void, object2->voidptr_0);
  }
  else
  {
    FUN_af41_00331254(frame.slot_38);
    cursor = (void *) GT_LOAD_P(void, object2->voidptr_0);
  }
  if (cursor != 0)
  {
    offset = 0;
    cursor = (void *) GT_LOAD_P(void, object2->voidptr_4);
    while (1)
    {
      FUN_0012658c((void *) (((u8 *) GT_LOAD_P(void, object->voidptr_0)) + (offset * 0x10)), *((u32 *) ((offset * 4) + cursor)));
      offset = offset + 1;
      if (object2->u32_0 <= offset)
        break;
      cursor = (void *) GT_LOAD_P(void, object2->voidptr_4);
    }

  }
  return;
}
