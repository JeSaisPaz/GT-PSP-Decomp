/* GT PSP EBOOT 0x00278be4 - leaf helper */
#include "p3_v10_r5_up49.h"
void p3v10_p3_v10_r5_up49_00278be4(u32 value, u32 value2, u32 value3)
{
  Frame_00278be4 frame;
  FUN_00265b3c(frame.slot_20, gt_ptr_from_u32(value2)); /* symbol string built in the frame slot */
  FUN_00278ba8(value, frame.slot_20, value3);
  FUN_00265d68(frame.slot_20);
  return;
}
