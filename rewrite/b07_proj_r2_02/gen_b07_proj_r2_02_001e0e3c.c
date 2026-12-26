/* GT PSP EBOOT 0x001e0e3c - leaf helper */
#include "b07_proj_r2_02.h"
float gen_b07_proj_r2_02_001e0e3c(Arg0Object_8d2063 *value)
{
  Frame_001e0e3c frame;
  FUN_a67a_0016635c(value, 0, 0, 0, frame.slot_20);
  return GenSubF(frame.slot_20[0], (float) (((s32) value->s16_124) + ((s32) value->s16_126)));
}
