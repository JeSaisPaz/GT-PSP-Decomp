/* GT PSP EBOOT 0x00375618 - leaf helper */
#include "p2r5_b13_01.h"
u32 p2r5_p2r5_b13_01_00375618(u32 value, u32 value2, u32 value3, void *value4)
{
  Frame_00375618 frame;
  s32 offset;
  s32 state;
  offset = value3 * value2;
  GT_STORE_P(frame.slot_28 , (void *) (&frame.slot_30));
  frame.slot_24 = 1;
  frame.slot_30 = value;
  frame.slot_2c = offset;
  frame.slot_20 = offset;
  state = FUN_00375074(value4, &frame.slot_28);
  if ((state != 0) && ((value3 = ((u32) (offset - frame.slot_20)) / value2, value2 == 0)))
  {
    GenTrap();
  }
  return value3;
}
