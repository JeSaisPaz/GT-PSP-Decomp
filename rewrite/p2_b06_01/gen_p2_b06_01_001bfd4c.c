/* GT PSP EBOOT 0x001bfd4c - leaf helper */
#include "p2_b06_01.h"
void gen_p2_b06_01_001bfd4c(float fvalue, Arg1Object_e20e84 *object2)
{
  float value_f;
  value_f = (float) FUN_00345f68(GenMulF(fvalue, 0.017453292f));
  object2->f32_0 = GenAddF(object2->f32_0, GenMulF(value_f, object2->f32_c));
  object2->f32_4 = GenAddF(object2->f32_4, GenMulF(value_f, object2->f32_10));
  return;
}
