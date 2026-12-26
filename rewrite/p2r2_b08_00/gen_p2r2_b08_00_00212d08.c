/* GT PSP EBOOT 0x00212d08 - leaf helper */
#include "p2r2_b08_00.h"
void gen_p2r2_b08_00_00212d08(Arg0Object_0e669a *object, u32 value2)
{
  Frame_00212d08 frame;
  FUN_001677ac(value2, &frame.slot_30, &frame.slot_2c);
  FUN_420f_00162b20(value2, &frame.slot_28, &frame.slot_24, &frame.slot_20, frame.slot_1c);
  frame.slot_30 = GenAddF((float) (frame.slot_28 + frame.slot_24), frame.slot_30);
  frame.slot_2c = GenAddF((float) (frame.slot_20 + frame.slot_1c[0]), frame.slot_2c);
  if (object->f32_0 < frame.slot_30)
  {
    object->f32_0 = frame.slot_30;
  }
  if (object->f32_4 < frame.slot_2c)
  {
    object->f32_4 = frame.slot_2c;
  }
  return;
}
