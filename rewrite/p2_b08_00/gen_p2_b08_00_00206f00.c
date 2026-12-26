/* GT PSP EBOOT 0x00206f00 - leaf helper */
#include "p2_b08_00.h"
void gen_p2_b08_00_00206f00(Arg0Object_873679 *object, float fvalue2, float fvalue3, float fvalue4)
{
  Frame_00206f00 frame;
  float value_f;
  value_f = object->f32_c;
  FUN_003260ec(&frame.slot_30, &frame.slot_2c, frame.slot_28, fvalue2, fvalue3, fvalue4);
  object->u32_10 = 0xffffffff;
  object->f32_0 = GenBitsF32((u32) frame.slot_30);
  object->f32_4 = GenBitsF32((u32) frame.slot_2c);
  object->f32_8 = GenBitsF32((u32) frame.slot_28[0]);
  object->f32_c = value_f;
  return;
}
