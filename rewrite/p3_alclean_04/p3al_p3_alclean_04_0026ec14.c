/* GT PSP EBOOT 0x0026ec14 - leaf helper */
#include "p3_alclean_04.h"
void p3al_p3_alclean_04_0026ec14(Arg0Object_1ff36b *object)
{
  Frame_0026ec14 frame;
  void *aux_ptr;
  u8 *temp_ptr;
  s32 offset;
  void *cursor;
  FUN_0026e8fc(object, 0);
  FUN_0026e9f8(object, 0);
  if (0 < object->s32_c)
  {
    offset = 0;
    cursor = GT_LOAD_P(void, object->voidptr_0);
    while (1)
    {
      temp_ptr = cursor + (offset * 4);
      offset = offset + 1;
      FUN_00272aa0(frame.slot_30);
      if (((void *) temp_ptr) != frame.slot_30)
      {
        FUN_00257ad8(temp_ptr, frame.slot_30[0]);
      }
      FUN_002579ec(frame.slot_30);
      if (object->s32_c <= offset)
        break;
      cursor = GT_LOAD_P(void, object->voidptr_0);
    }

  }
  return;
}
