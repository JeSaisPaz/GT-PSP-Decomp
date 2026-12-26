/* GT PSP EBOOT 0x00126454 - leaf helper */
#include "p2r9g_b04_00.h"
void p2r9g_p2r9g_b04_00_00126454(Arg0Object_0923f8 *object, Arg1Object_7cdaae *object2)
{
  Frame_00126454 frame;
  void *temp_ptr;
  u32 offset;
  s32 delta;
  void *cursor;
  offset = object2->u32_0;
  FUN_00126424(frame.slot_3c);
  temp_ptr = (void *) GT_LOAD_P(void, object->voidptr_4);
  cursor = (void *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) ((void *) (((u8 *) temp_ptr) - object->s32_0)))) >> 2));
  if (offset < ((u32) (((s32) ((__INTPTR_TYPE__) cursor)) * (-0x49249249))))
  {
    FUN_003dae7c(object, (void *) (((u8 *) GT_LOAD_P(void, object->voidptr_0)) + (offset * 0x1c)), temp_ptr);
  }
  else
  {
    fn_str_vector_m_fill_insert_003db434(object, temp_ptr, offset + (((s32) ((__INTPTR_TYPE__) cursor)) * 0x49249249), frame.slot_3c);
  }
  FUN_003d97c8(frame.slot_2c, frame.slot_28, frame.slot_3f);
  if (frame.slot_2c != 0)
  {
    FUN_af41_00331254(frame.slot_2c);
  }
  FUN_003d97b8(frame.slot_38, frame.slot_34, &frame.slot_40);
  if (frame.slot_38 == 0)
  {
    offset = object2->u32_0;
  }
  else
  {
    FUN_af41_00331254(frame.slot_38);
    offset = object2->u32_0;
  }
  if (offset != 0)
  {
    offset = 0;
    cursor = 0;
    do
    {
      delta = offset * 4;
      offset = offset + 1;
      FUN_0012637c(((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(void, object->voidptr_0))) + cursor, *((u32 *) (delta + GT_LOAD_P(void, object2->voidptr_4))));
      cursor = cursor + 0x1c;
    }
    while (offset < object2->u32_0);
  }
  return;
}
