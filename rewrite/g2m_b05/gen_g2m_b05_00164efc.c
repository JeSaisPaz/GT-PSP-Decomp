/* GT PSP EBOOT 0x00164efc - leaf helper */
#include "g2m_b05.h"
void gen_g2m_b05_00164efc(Arg0Object_88d8a5 *value, Arg1Object_0e669a *object2)
{
  float value_f;
  value->f32_ac = object2->f32_0;
  value_f = object2->f32_4;
  value->u32_e0 = value->u32_e0 | 0x100000;
  value->f32_b0 = value_f;
  return;
}
