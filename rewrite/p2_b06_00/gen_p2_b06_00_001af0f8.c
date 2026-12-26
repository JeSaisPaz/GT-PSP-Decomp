/* GT PSP EBOOT 0x001af0f8 - leaf helper */
#include "p2_b06_00.h"
void gen_p2_b06_00_001af0f8(Arg2Object_dcc0bc *object, u32 value2, Arg2Object_dcc0bc *object3)
{
  Frame_001af0f8 frame;
  frame.slot_1c = object3->f32_4;
  frame.slot_20 = object3->f32_0;
  frame.slot_18 = GenAddF(frame.slot_20, object3->f32_8);
  frame.slot_14 = GenAddF(frame.slot_1c, object3->f32_c);
  FUN_00346d64(&frame.slot_20, value2, &frame.slot_20);
  FUN_00346d64(&frame.slot_18, value2, &frame.slot_18);
  object->f32_0 = frame.slot_20;
  object->f32_4 = frame.slot_1c;
  object->f32_c = GenSubF(frame.slot_14, frame.slot_1c);
  object->f32_8 = GenSubF(frame.slot_18, frame.slot_20);
  return;
}
