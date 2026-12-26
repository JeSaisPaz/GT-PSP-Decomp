/* GT PSP EBOOT 0x00445480 - leaf helper */
#include "p3_v10_r8u_t07.h"
void p3v10_p3_v10_r8u_t07_00445480(u16 *object, s16 *object2, Arg2Object_cd63f9 *object3)
{
  Frame_00445480 frame;
  s16 word;
  s32 state;
  s32 offset;
  u32 value;
  u32 data_word;
  offset = ((u8 *) object2) - ((u8 *) object);
  state = offset >> 1;
  data_word = object3->u32_0;
  value = object3->u32_4;
  while (1 < state)
  {
    offset = offset + (-2);
    object2 = (s16 *) (((u8 *) object2) + (-2));
    word = *object2;
    state = offset >> 1;
    *object2 = *object;
    frame.slot_30 = data_word;
    frame.slot_2c = value;
    FUN_0044535c(object, 0, state, (s32) word, &frame.slot_30);
  }

  return;
}
