/* GT PSP EBOOT 0x002113c4 - leaf helper */
#include "p2r2_b08_00.h"
void gen_p2r2_b08_00_002113c4(Arg0Object_93b559 *object, float *object2, float *object3, float *object4, float *object5)
{
  /* rotate the four edge midpoints of the box and take their bounds */
  float points[8];
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  float mid_x;
  float mid_y;
  s32 index;
  factor_f = 1.0f;
  ratio_f = 0.0f;
  if (object->s32_0 == 0)
  {
    factor_f = object->f32_4;
    ratio_f = GenNegF(object->f32_8);
  }
  mid_x = GenMulF(GenAddF(*object2, *object4), 0.5f);
  mid_y = GenMulF(GenAddF(*object3, *object5), 0.5f);
  points[0] = mid_x;
  points[1] = *object3;
  points[2] = *object4;
  points[3] = mid_y;
  points[4] = mid_x;
  points[5] = *object5;
  points[6] = *object2;
  points[7] = mid_y;
  *object2 = 999999.0f;
  *object4 = -999999.0f;
  *object3 = 999999.0f;
  *object5 = -999999.0f;
  for (index = 0; index != 8; index = index + 2)
  {
    scale_f = GenSubF(GenMulF(factor_f, points[index]), GenMulF(ratio_f, points[index + 1]));
    value_f = GenAddF(GenMulF(ratio_f, points[index]), GenMulF(factor_f, points[index + 1]));
    if (scale_f < (*object2))
    {
      *object2 = scale_f;
    }
    if ((*object4) < scale_f)
    {
      *object4 = scale_f;
    }
    if (value_f < (*object3))
    {
      *object3 = value_f;
    }
    if ((*object5) < value_f)
    {
      *object5 = value_f;
    }
  }
  return;
}
