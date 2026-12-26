/* GT PSP EBOOT 0x00447740 - leaf helper */
#include "p3_v10_r8u_t08.h"
void p3v10_p3_v10_r8u_t08_00447740(Arg0Object_20387f *object)
{
  Frame_00447740 frame;
  frame.slot_18 = object->s32_4;
  frame.slot_1c = object->s32_0;
  frame.slot_14 = object->s32_8;
  object->s32_8 = 0;
  object->s32_0 = 0;
  object->s32_4 = 0;
  FUN_004458b4(frame.slot_1c, frame.slot_18, frame.slot_20);
  if (frame.slot_1c != 0)
  {
    FUN_00331254(frame.slot_1c);
  }
  return;
}
