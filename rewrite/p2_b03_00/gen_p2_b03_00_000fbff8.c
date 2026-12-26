/* GT PSP EBOOT 0x000fbff8 - leaf helper */
#include "p2_b03_00.h"
void gen_p2_b03_00_000fbff8(Arg0Object_9c1fe3 *value, Arg1Object_e2c039 *object2)
{
  Frame_000fbff8 frame;
  frame.slot_1c[0] = object2->u32_4;
  FUN_003cea80(value, frame.slot_1c);
  frame.slot_20 = object2->u32_8;
  FUN_003cea58(((void *) value) + 0x10, &frame.slot_20);
  value->u16_1c = object2->u16_0;
  value->u16_1e = object2->u16_2;
  return;
}
