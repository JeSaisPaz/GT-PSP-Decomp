/* GT PSP EBOOT 0x00068b54 - leaf helper */
#include "p3_alclean_00.h"
void p3al_p3_alclean_00_00068b54(Arg0Object_8bd0b0 *value, s32 value2, u32 value3_word)
{
  u8 value3 = (u8) value3_word;
  Frame_00068b54 frame;
  LocalView_p3_alclean_00_00068b54_tmp *object_ptr;
  void *cursor;
  void *aux_ptr;
  cursor = GT_LOAD_P(void, value->voidptr_4);
  aux_ptr = cursor + 0x1dc;
  frame.slot_20[0] = value2;
  object_ptr = FUN_0038fae8(aux_ptr, frame.slot_20);
  if (((cursor + 0x1e0) == object_ptr) || (frame.slot_20[0] < object_ptr->s32_10))
  {
    frame.slot_30 = frame.slot_20[0];
    frame.slot_2c = 0;
    object_ptr = FUN_003900d8(aux_ptr, object_ptr, &frame.slot_30);
    object_ptr->u8_14 = value3;
  }
  else
  {
    object_ptr->u8_14 = value3;
  }
  return;
}
