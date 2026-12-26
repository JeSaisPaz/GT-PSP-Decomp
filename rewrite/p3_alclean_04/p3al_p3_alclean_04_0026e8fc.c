/* GT PSP EBOOT 0x0026e8fc - leaf helper */
#include "p3_alclean_04.h"
void p3al_p3_alclean_04_0026e8fc(Arg0Object_f63e78 *object, s32 value2)
{
  Frame_0026e8fc frame;
  void *aux_ptr;
  u8 *temp_ptr;
  s32 offset;
  s32 delta;
  void *cursor;
  delta = object->s32_18;
  value2 = object->s32_14 + value2;
  if (value2 <= delta)
  {
    offset = delta << 2;
    cursor = GT_LOAD_P(void, object->voidptr_0);
    while (1)
    {
      FUN_00272aa0(frame.slot_30);
      temp_ptr = cursor + offset;
      delta = delta + (-1);
      offset = offset + (-4);
      if (((void *) temp_ptr) != frame.slot_30)
      {
        FUN_00257ad8(temp_ptr, frame.slot_30[0]);
      }
      FUN_002579ec(frame.slot_30);
      if (delta < value2)
        break;
      cursor = GT_LOAD_P(void, object->voidptr_0);
    }

  }
  object->s32_18 = value2 + (-1);
  return;
}
