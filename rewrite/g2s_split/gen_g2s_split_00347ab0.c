/* GT PSP EBOOT 0x00347ab0 - leaf helper */
#include "g2s_split.h"
void gen_g2s_split_00347ab0(u32 value, Arg1Object_dcc0bc *object2, void *object3)
{
  Frame_00347ab0 frame;
  FUN_003474a0(value, &frame.slot_20, object3);
  object2->f32_4 = GenBitsF32((u32) frame.slot_1c);
  object2->f32_0 = GenBitsF32((u32) frame.slot_20);
  object2->f32_c = GenBitsF32((u32) frame.slot_14);
  object2->f32_8 = GenBitsF32((u32) frame.slot_18);
  return;
}
