/* GT PSP EBOOT 0x000f2dfc - leaf helper */
#include "p2_b03_00.h"
void gen_p2_b03_00_000f2dfc(float value_float, float value2_float, Arg2Object_59493b *value3, void *value4, void *value5, void *value6)
{
  u32 value = gt_fpu_bits(value_float);
  u32 value2 = gt_fpu_bits(value2_float);
  Frame_000f2dfc frame;
  FUN_000f23c8(gt_fpu_from_bits(0x45f61000), gt_fpu_from_bits(0x40266666), GenBitsF32((u32) 0x3a83126f), frame.slot_50);
  FUN_000f3364(value3, value4, value5, frame.slot_50);
  value3->u32_34 = value2;
  value3->u32_38 = 0x41d80000;
  value3->f32_4c = GenDivF(GenMulF(GenMulF(frame.slot_44, 0.5f), frame.slot_4c), frame.slot_48);
  FUN_000f2c54(((void *) value3) + 0x50, value6);
  value3->u32_70 = 0xbe60389b;
  value3->u32_6c = value;
  value3->u32_100 = (value3->u32_100 & 0xfffff7ff) | 0x400;
  value3->u8_100 = 0;
  return;
}
