/* GT PSP EBOOT 0x001af190 - leaf helper */
#include "p2_b06_00.h"
void gen_p2_b06_00_001af190(Arg0Object_dcc0bc *object, u32 value2)
{
  Frame_001af190 frame;
  frame.slot_20 = 0;
  frame.slot_1c = 0;
  frame.slot_18 = 0;
  frame.slot_14 = 0;
  FUN_001af0f8(&frame.slot_20, value2, object);
  if (((void *) object) != (&frame.slot_20))
  {
    object->f32_0 = GenBitsF32((u32) frame.slot_20);
    object->f32_c = GenBitsF32((u32) frame.slot_14);
    object->f32_4 = GenBitsF32((u32) frame.slot_1c);
    object->f32_8 = GenBitsF32((u32) frame.slot_18);
  }
  return;
}
