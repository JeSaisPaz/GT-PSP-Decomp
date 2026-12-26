/* GT PSP EBOOT 0x001e16d4 - leaf helper */
#include "b07_proj_r2_02.h"
float gen_b07_proj_r2_02_001e16d4(Arg0Object_890540 *value)
{
  Frame_001e16d4 frame;
  FUN_91ba_0016635c(value, 0, 0, frame.slot_20, 0);
  return GenSubF(frame.slot_20[0], (float) (((s32) value->s16_120) + ((s32) value->s16_122)));
}
