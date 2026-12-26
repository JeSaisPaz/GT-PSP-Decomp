/* GT PSP EBOOT 0x0006831c - leaf helper */
#include "p3_alclean_00.h"
u32 p3al_p3_alclean_00_0006831c(Arg0Object_8bd0b0 *value, s32 value2)
{
  Frame_0006831c frame;
  u8 word;
  LocalView_p3_alclean_00_0006831c_tmp *object_ptr;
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
    word = object_ptr->u8_14;
  }
  else
  {
    word = object_ptr->u8_14;
  }
  return (u8) (word);
}
