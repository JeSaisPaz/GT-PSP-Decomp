/* GT PSP EBOOT 0x001f2624 - leaf helper */
#include "b07_proj_03.h"
void gen_b07_proj_03_001f2624(float fvalue, Arg1Object_62c5d8 *value2)
{
  value2->f32_88 = GenMulF(GenAbsF(fvalue), 60.0f);
  return;
}
