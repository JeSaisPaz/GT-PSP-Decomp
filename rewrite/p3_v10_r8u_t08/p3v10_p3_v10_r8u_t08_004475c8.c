/* GT PSP EBOOT 0x004475c8 - leaf helper */
#include "p3_v10_r8u_t08.h"
void p3v10_p3_v10_r8u_t08_004475c8(Arg0Object_49bf41 *object, Arg1Object_c76783 *object2, Arg0Object_49bf41 *object3)
{
  float value_f;
  float scale_f;
  float ratio_f;
  if (object == object3)
  {
    ratio_f = object2->f32_0;
    scale_f = object2->f32_4;
    value_f = object2->f32_8;
    object->f32_0 = GenAddF(GenAddF(GenAddF(GenMulF(ratio_f, object->f32_0), 0.0f), GenMulF(scale_f, object->f32_4)), GenMulF(value_f, object->f32_8));
    object->f32_8 = GenAddF(GenAddF(GenAddF(GenMulF(ratio_f, object->f32_18), 0.0f), GenMulF(scale_f, object->f32_1c)), GenMulF(value_f, object->f32_20));
    object->f32_4 = GenAddF(GenAddF(GenAddF(GenMulF(ratio_f, object->f32_c), 0.0f), GenMulF(scale_f, object->f32_10)), GenMulF(value_f, object->f32_14));
  }
  else
  {
    object->f32_0 = GenAddF(GenAddF(GenAddF(GenMulF(object2->f32_0, object3->f32_0), 0.0f), GenMulF(object2->f32_4, object3->f32_4)), GenMulF(object2->f32_8, object3->f32_8));
    object->f32_4 = GenAddF(GenAddF(GenAddF(GenMulF(object2->f32_0, object3->f32_c), 0.0f), GenMulF(object2->f32_4, object3->f32_10)), GenMulF(object2->f32_8, object3->f32_14));
    object->f32_8 = GenAddF(GenAddF(GenAddF(GenMulF(object2->f32_0, object3->f32_18), 0.0f), GenMulF(object2->f32_4, object3->f32_1c)), GenMulF(object2->f32_8, object3->f32_20));
  }
  return;
}
