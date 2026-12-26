/* GT PSP EBOOT 0x00204384 - leaf helper */
#include "p2_b08_00.h"
void *gen_p2_b08_00_00204384(void *value, Arg1Object_95caeb *value2)
{
  Frame_00204384 frame;
  u32 result;
  FUN_0031c920(frame.slot_1c, gen_arru8_00489dac);
  result = FUN_0031c968(frame.slot_1c, (value2->u32_1a0 & 0xff) >> 6);
  FUN_bf3f_00381eb8(value, result, frame.slot_20);
  return value;
}
