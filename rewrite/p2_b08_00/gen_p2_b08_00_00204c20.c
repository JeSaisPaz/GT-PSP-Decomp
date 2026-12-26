/* GT PSP EBOOT 0x00204c20 - leaf helper */
#include "p2_b08_00.h"
void gen_p2_b08_00_00204c20(Arg0Object_a5899f *object)
{
  FUN_00167df8(object);
  GT_STORE_P(object->ptr_0 , gen_tbl_004b8288);
  GT_STORE_P(object->ptr_38 , gen_tbl_004b84c0);
  object->u32_f0 = 0;
  object->u32_ec = 0;
  object->u32_fc = 0;
  object->u32_f8 = 0;
  object->u32_e8 = 0;
  object->u32_f4 = 0;
  object->u32_100 = 0;
  object->u32_108 = 0;
  object->u32_104 = 0;
  FUN_001f609c(((void *) object) + 0x10c);
  object->u32_11c = 0;
  object->u32_120 = 0;
  object->f32_130 = GenBitsF32((u32) 0x3f800000);
  object->u32_140 = 0xffffffff;
  object->f32_134 = GenBitsF32((u32) 0x3f800000);
  object->f32_138 = GenBitsF32((u32) 0x3f800000);
  object->u32_13c = 0;
  object->u32_150 = 0;
  object->u32_154 = 0;
  object->u32_158 = 0;
  object->f32_160 = GenBitsF32((u32) 0x3f000000);
  object->f32_168 = GenBitsF32((u32) 0x3f000000);
  object->f32_16c = GenBitsF32((u32) 0x3f800000);
  object->u32_170 = 0xffffffff;
  object->f32_164 = GenBitsF32((u32) 0x3f000000);
  object->u32_180 = 0;
  object->u32_190 = 0xffffffff;
  object->u32_184 = 0;
  object->u32_188 = 0;
  object->u32_18c = 0;
  object->u32_1a0 = object->u32_1a0 & 0xffffff00;
  return;
}
