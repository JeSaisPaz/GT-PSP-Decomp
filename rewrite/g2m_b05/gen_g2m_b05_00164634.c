/* GT PSP EBOOT 0x00164634 - leaf helper */
#include "g2m_b05.h"
void gen_g2m_b05_00164634(Arg0Object_6adaee *value, Arg1Object_0e669a *object2)
{
  float value_f;
  value->f32_bc = object2->f32_0;
  value_f = object2->f32_4;
  value->u32_e0 = value->u32_e0 | 0x100000;
  value->f32_c0 = value_f;
  return;
}
