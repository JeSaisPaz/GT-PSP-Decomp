/* GT PSP EBOOT 0x001121dc - leaf helper */
#include "b04_course_r2_00.h"
void gen_b04_course_r2_00_001121dc(float value, float value2)
{
  gen_fdata_004ee070 = value2;
  gen_fdata_004ee06c = value;
  return;
}
