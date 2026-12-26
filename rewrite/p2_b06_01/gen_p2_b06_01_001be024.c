/* GT PSP EBOOT 0x001be024 - leaf helper */
#include "p2_b06_01.h"
void gen_p2_b06_01_001be024(float value, Arg1Object_dcc0bc *object2, Arg1Object_dcc0bc *object3, Arg3Object_b293d0 *object4)
{
  if ((((object2->f32_0 == object3->f32_0) && (object2->f32_4 == object3->f32_4)) && (object2->f32_8 == object3->f32_8)) && (object2->f32_c == object3->f32_c))
  {
    return;
  }
  FUN_8295_001bdfdc(*((float *) object4), value, &object2->f32_0, &object3->f32_0);
  FUN_8295_001bdfdc(gt_fpu_from_bits(object4->u32_4), value, &object2->f32_4, &object3->f32_4);
  FUN_8295_001bdfdc(gt_fpu_from_bits(object4->u32_8), value, &object2->f32_8, &object3->f32_8);
  FUN_8295_001bdfdc(gt_fpu_from_bits(object4->u32_c), value, &object2->f32_c, &object3->f32_c);
  return;
}
