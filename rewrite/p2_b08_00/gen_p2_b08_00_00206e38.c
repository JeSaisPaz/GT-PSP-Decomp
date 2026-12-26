/* GT PSP EBOOT 0x00206e38 - leaf helper */
#include "p2_b08_00.h"
#include "../include/gt_fpu.h"
float gen_p2_b08_00_00206e38(u32 value)
{
  Frame_00206e38 frame;
  FUN_00206d9c(value, frame.slot_20, frame.slot_1c, frame.slot_18);
  return gt_fpu_from_bits(frame.slot_18[0]);
}
