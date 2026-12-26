/* GT PSP EBOOT 0x001c6760 - leaf helper */
#include "b07_proj_r2_00.h"
void gen_b07_proj_r2_00_001c6760(Arg1Object_744368 *value, Arg1Object_744368 *value2)
{
  u32 word;
  float value_f;
  FUN_002090cc(value, value2);
  if (value2 != 0)
  {
    word = value2->u32_120;
    value_f = value2->f32_124;
    value->f32_128 = value2->f32_128;
    value->u32_120 = word;
    value->f32_124 = value_f;
  }
  return;
}
