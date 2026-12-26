/* GT PSP EBOOT 0x004477a0 - leaf helper */
#include "p3_v10_r8u_t08.h"
void p3v10_p3_v10_r8u_t08_004477a0(Arg0Object_20387f *object)
{
  Frame_004477a0 frame;
  frame.slot_18 = object->s32_4;
  frame.slot_1c = object->s32_0;
  frame.slot_14 = object->s32_8;
  object->s32_8 = 0;
  object->s32_0 = 0;
  object->s32_4 = 0;
  FUN_004458c4(frame.slot_1c, frame.slot_18, frame.slot_20);
  if (frame.slot_1c != 0)
  {
    FUN_00331254(frame.slot_1c);
  }
  return;
}
