/* GT PSP EBOOT 0x00206e60 - leaf helper */
#include "p2_b08_00.h"
float gen_p2_b08_00_00206e60(u32 value)
{
  Frame_00206e60 frame;
  FUN_00206d9c(value, &frame.slot_20, &frame.slot_1c, frame.slot_18);
  if (0.25f <= frame.slot_1c)
  {
    frame.slot_20 = GenAddF(frame.slot_20, 0.33333334f);
    if (1.0f < frame.slot_20)
    {
      frame.slot_20 = GenSubF(frame.slot_20, 1.0f);
    }
    frame.slot_18[0] = GenAddF(GenMulF(frame.slot_20, 3.0f), 1.0f);
  }
  else
  {
    frame.slot_18[0] = GenSubF(1.0f, frame.slot_18[0]);
  }
  return GenMulF(frame.slot_18[0], 0.25f);
}
