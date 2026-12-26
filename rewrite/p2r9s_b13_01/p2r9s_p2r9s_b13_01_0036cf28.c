/* GT PSP EBOOT 0x0036cf28 - leaf helper */
#include "p2r9s_b13_01.h"
s64 p2r9s_p2r9s_b13_01_0036cf28(float fvalue, u32 value, u32 value2, u32 value3, u32 value4)
{
  Frame_0036cf28 frame;
  (void) value;
  (void) value2;
  (void) value3;
  frame.slot_30 = gt_fpu_bits(fvalue);
  FUN_0036df2c(&frame.slot_30, &frame.slot_2c);
  return FUN_0036de98(frame.slot_2c, frame.slot_28, frame.slot_24, value4, frame.slot_20 << 0x1e, frame.slot_20 >> 2);
}
