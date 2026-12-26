/* GT PSP EBOOT 0x001ed7ec - leaf helper */
#include "b07_proj_03.h"
void gen_b07_proj_03_001ed7ec(float fvalue, float fvalue2, Arg2Object_e7f829 *value3)
{
  FUN_00166bf4(fvalue, fvalue2, value3);
  value3->f32_26c = GenAddF(GenMulF(fvalue, value3->f32_26c), 0.5f);
  value3->f32_270 = GenAddF(GenMulF(fvalue2, value3->f32_270), 0.5f);
  return;
}
