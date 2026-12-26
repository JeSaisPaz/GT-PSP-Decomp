/* GT PSP EBOOT 0x00446cd0 - leaf helper */
#include "p3_v10_r8u_t07.h"
void p3v10_p3_v10_r8u_t07_00446cd0(Arg0Object_c76783 *object, float *object2)
{
  object->f32_0 = GenMulF(object->f32_0, *object2);
  object->f32_4 = GenMulF(object->f32_4, *object2);
  object->f32_8 = GenMulF(object->f32_8, *object2);
  return;
}
