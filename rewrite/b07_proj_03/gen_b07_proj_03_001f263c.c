/* GT PSP EBOOT 0x001f263c - leaf helper */
#include "b07_proj_03.h"
void gen_b07_proj_03_001f263c(float fvalue, Arg1Object_337795 *value2)
{
  if (fvalue <= 0.0f)
  {
    fvalue = 1.0f;
  }
  value2->f32_88 = GenDivF(GenAbsF(GenSubF(value2->f32_84, value2->f32_80)), fvalue);
  return;
}
