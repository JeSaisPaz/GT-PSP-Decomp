/* GT PSP EBOOT 0x001c3234 - leaf helper */
#include "b07_proj_r2_00.h"
u32 gen_b07_proj_r2_00_001c3234(u32 value, u32 value2, u32 value3)
{
  Frame_001c3234 frame;
  FUN_001c319c(frame.slot_20, value2, value3);
  FUN_650c_00165244(value, frame.slot_20);
  FUN_002579ec(frame.slot_20);
  return value;
}
