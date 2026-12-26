/* GT PSP EBOOT 0x00206e10 - leaf helper */
#include "p2_b08_00.h"
float gen_p2_b08_00_00206e10(u32 value)
{
  Frame_00206e10 frame;
  FUN_00206d9c(value, frame.slot_20, &frame.slot_1c, frame.slot_18);
  return frame.slot_1c;
}
