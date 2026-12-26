/* GT PSP EBOOT 0x00278ba8 - leaf helper */
#include "p3_v10_r5_up49.h"
void p3v10_p3_v10_r5_up49_00278ba8(void *value, u32 value2, u32 value3)
{
  Frame_00278ba8 frame;
  FUN_00277544(frame.slot_20, value2, value3);
  FUN_002785c8(value, frame.slot_20);
  FUN_002579ec(frame.slot_20);
  return;
}
