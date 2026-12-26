/* GT PSP EBOOT 0x003e50d8 - leaf helper */
#include "p2_b15_00.h"
u32 gen_p2_b15_00_003e50d8(u32 value, Arg1Object_0e669a *object2)
{
  Frame_003e50d8 frame;
  frame.slot_1c = object2->f32_4;
  frame.slot_20 = object2->f32_0;
  FUN_fix6ded7a_001722f4(value, &frame.slot_20);
  return value;
}
