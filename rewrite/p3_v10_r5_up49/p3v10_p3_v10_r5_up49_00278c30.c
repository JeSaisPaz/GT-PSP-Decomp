/* GT PSP EBOOT 0x00278c30 - leaf helper */
#include "p3_v10_r5_up49.h"
void p3v10_p3_v10_r5_up49_00278c30(void *value, u32 value2)
{
  Frame_00278c30 frame;
  u32 result;
  frame.slot_30 = value2;
  thunk_FUN_00257ab8(frame.slot_2c, &frame.slot_30);
  result = FUN_00277cc0(value2);
  FUN_0028da38(frame.slot_28, result, frame.slot_2c);
  FUN_002785c8(value, frame.slot_28);
  FUN_002579ec(frame.slot_28);
  FUN_002579ec(frame.slot_2c);
  return;
}
