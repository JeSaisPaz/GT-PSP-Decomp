/* GT PSP EBOOT 0x001f2670 - leaf helper */
#include "b07_proj_03.h"
void gen_b07_proj_03_001f2670(Arg0Object_70a1cb *value)
{
  float value_f;
  if (value->u8_98 == '\0')
  {
    value_f = value->f32_84;
    if (value->f32_80 < value_f)
    {
      value_f = GenAddF(value_f, GenAbsF(value->f32_90));
    }
    else
    {
      value_f = GenSubF(value_f, GenAbsF(value->f32_90));
    }
  }
  else
  {
    value_f = value->f32_80;
    if (value_f < value->f32_84)
    {
      value_f = GenSubF(value_f, GenAbsF(value->f32_94));
    }
    else
    {
      value_f = GenAddF(value_f, GenAbsF(value->f32_94));
    }
  }
  value->f32_7c = value_f;
  return;
}
