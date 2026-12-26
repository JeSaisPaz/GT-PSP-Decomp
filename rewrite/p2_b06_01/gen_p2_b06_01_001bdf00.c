/* GT PSP EBOOT 0x001bdf00 - leaf helper */
#include "p2_b06_01.h"
void gen_p2_b06_01_001bdf00(float value, Arg1Object_dcc0bc *object2, Arg1Object_dcc0bc *object3)
{
  if ((((object2->f32_0 == object3->f32_0) && (object2->f32_4 == object3->f32_4)) && (object2->f32_8 == object3->f32_8)) && (object2->f32_c == object3->f32_c))
  {
    return;
  }
  FUN_001bdeac(value, object2, object3);
  FUN_5d39_001bdeac(value, &object2->f32_4, &object3->f32_4);
  FUN_5d39_001bdeac(value, &object2->f32_8, &object3->f32_8);
  FUN_5d39_001bdeac(value, &object2->f32_c, &object3->f32_c);
  return;
}
