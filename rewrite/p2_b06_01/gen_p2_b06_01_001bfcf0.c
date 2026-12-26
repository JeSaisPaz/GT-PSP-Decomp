/* GT PSP EBOOT 0x001bfcf0 - leaf helper */
#include "p2_b06_01.h"
void gen_p2_b06_01_001bfcf0(float fvalue, Arg1Object_e20e84 *object2)
{
  float value_f;
  value_f = (float) FUN_00345f68(GenMulF(fvalue, 0.017453292f));
  object2->f32_c = GenAddF(object2->f32_c, GenMulF(value_f, object2->f32_0));
  object2->f32_10 = GenAddF(object2->f32_10, GenMulF(value_f, object2->f32_4));
  return;
}
