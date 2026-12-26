/* GT PSP EBOOT 0x001bdae0 - leaf helper */
#include "p2_b06_01.h"
void gen_p2_b06_01_001bdae0(Arg0Object_07649f *value)
{
  Frame_001bdae0 frame;
  if (value->s32_78 != 0)
  {
    FUN_bd81_0016635c(value->s32_78, 0, 0, &frame.slot_30, frame.slot_2c);
    FUN_001bd72c(value, value->u32_78);
    frame.slot_1c = value->f32_94;
    frame.slot_20 = value->f32_90;
    frame.slot_14 = frame.slot_2c[0];
    frame.slot_18 = frame.slot_30;
    FUN_fixb02222_001bd9e8(value->f32_a0, value, &frame.slot_20);
    FUN_001bdad4(value);
  }
  return;
}
