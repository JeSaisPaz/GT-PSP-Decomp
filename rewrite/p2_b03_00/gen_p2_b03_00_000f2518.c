/* GT PSP EBOOT 0x000f2518 - leaf helper */
#include "p2_b03_00.h"
float gen_p2_b03_00_000f2518(Arg0Object_dc12f0 *object)
{
  float value_f;
  float scale_f;
  object->f32_0 = GenBitsF32((u32) 0x411ccccd);
  object->f32_4 = GenBitsF32((u32) 0x3f978d50);
  object->f32_8 = GenBitsF32((u32) 0x3798ac34);
  object->f32_c = GenBitsF32((u32) 0x37812f40);
  object->f32_10 = GenBitsF32((u32) 0x43929333);
  object->f32_18 = GenBitsF32((u32) 0x40000000);
  object->f32_1c = GenBitsF32((u32) 0x3f800000);
  object->f32_14 = GenBitsF32((u32) 0x3e051eb8);
  object->f32_20 = GenBitsF32((u32) 0x42700000);
  value_f = FUN_003622c4(GenBitsF32((u32) 0x3f860a92));
  object->f32_24 = value_f;
  scale_f = FUN_00362524(GenBitsF32((u32) 0x3f860a92));
  object->f32_28 = scale_f;
  return scale_f;
}
