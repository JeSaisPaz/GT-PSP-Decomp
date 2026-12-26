/* GT PSP EBOOT 0x00294e14 - leaf helper */
#include "p3_alclean_04.h"
void p3al_p3_alclean_04_00294e14(Arg0Object_352c4b *value, s32 value2, s32 value3)
{
  Frame_00294e14 frame;
  u32 *aux_ptr;
  void *cursor;
  u8 *temp_ptr;
  s32 offset;
  s32 delta;
  s32 distance;
  if (value2 < value3)
  {
    offset = value2 * 4;
    thunk_FUN_422e_00272abc(frame.slot_40, (void *) (((u8 *) GT_LOAD_P(void, value->voidptr_14)) + offset));
    cursor = GT_LOAD_P(void, value->voidptr_14);
    distance = 0;
    aux_ptr = offset + cursor;
    delta = offset;
    do
    {
      delta = delta + 4;
      distance = distance + 1;
      offset = offset + 4;
      if ((delta + cursor) != aux_ptr)
      {
        FUN_00257ad8(aux_ptr, *((u32 *) (delta + cursor)));
        cursor = GT_LOAD_P(void, value->voidptr_14);
      }
      aux_ptr = offset + cursor;
    }
    while ((value3 - value2) != distance);
    temp_ptr = cursor + (value3 * 4);
    if (((void *) temp_ptr) != frame.slot_40)
    {
      FUN_00257ad8(temp_ptr, frame.slot_40[0]);
    }
    FUN_002579ec(frame.slot_40);
  }
  if (value3 < value2)
  {
    offset = value2 * 4;
    thunk_FUN_422e_00272abc(frame.slot_40, (void *) (((u8 *) GT_LOAD_P(void, value->voidptr_14)) + offset));
    cursor = GT_LOAD_P(void, value->voidptr_14);
    aux_ptr = cursor + offset;
    delta = offset;
    do
    {
      delta = delta + (-4);
      offset = offset + (-4);
      value2 = value2 + (-1);
      if ((cursor + delta) != aux_ptr)
      {
        FUN_00257ad8(aux_ptr, *((u32 *) (cursor + delta)));
        cursor = GT_LOAD_P(void, value->voidptr_14);
      }
      aux_ptr = cursor + offset;
    }
    while (value3 < value2);
    temp_ptr = cursor + (value3 * 4);
    if (((void *) temp_ptr) != frame.slot_40)
    {
      FUN_00257ad8(temp_ptr, frame.slot_40[0]);
    }
    FUN_002579ec(frame.slot_40);
  }
  return;
}
