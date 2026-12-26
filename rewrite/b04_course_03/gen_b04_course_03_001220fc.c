/* GT PSP EBOOT 0x001220fc - leaf helper */
#include "b04_course_03.h"
float gen_b04_course_03_001220fc(float value, float fvalue2, float fvalue3)
{
  float value_f;
  (void) value;
  value_f = (float) FUN_003622c4(value);
  return GenMulF(GenMulF(value_f, GenMulF(fvalue2, 0.5f)), fvalue3);
}
