/* GT PSP EBOOT 0x001ffabc - leaf helper */
#include "p2r5_b07_01.h"
void *p2r5_p2r5_b07_01_001ffabc(void *value, void *value2, s32 value3)
{
  Frame_001ffabc frame;
  FUN_00283eec(frame.slot_20, GenBitsF32(*((u32 *) ((value2 + (value3 * 4)) + 0x20))));
  thunk_FUN_00257a78(value, frame.slot_20);
  FUN_002579ec(frame.slot_20);
  return value;
}
