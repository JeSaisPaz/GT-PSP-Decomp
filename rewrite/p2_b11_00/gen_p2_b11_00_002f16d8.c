/* GT PSP EBOOT 0x002f16d8 - leaf helper */
#include "p2_b11_00.h"
void gen_p2_b11_00_002f16d8(Arg1Object_dcc0bc *object, Arg1Object_dcc0bc *object2, Arg2Object_c76783 *object3, u32 value4)
{
  float value_f;
  float scale_f;
  float ratio_f;
  value_f = object2->f32_4;
  ratio_f = object2->f32_8;
  scale_f = object2->f32_c;
  object->f32_0 = object2->f32_0;
  object->f32_4 = value_f;
  object->f32_8 = ratio_f;
  object->f32_c = scale_f;
  switch (value4)
  {
    case 0:
      FUN_00348030(object3->f32_8, object);
      FUN_00347f18(object3->f32_4, object);
      FUN_00347e00(object3->f32_0, object);
      return;

    case 1:
      FUN_00348b74(object3->f32_0, object3->f32_4, object3->f32_8, object);
      return;

    case 2:
      FUN_00348cbc(object3->f32_0, object3->f32_4, object3->f32_8, object);
      return;

    case 3:
      FUN_003488e4(object3->f32_0, object3->f32_4, object3->f32_8, object);
      return;

    case 4:
      FUN_00348a2c(object3->f32_0, object3->f32_4, object3->f32_8, object);
      return;

    case 5:
      FUN_00348e04(object3->f32_0, object3->f32_4, object3->f32_8, object);
      return;

    default:
      return;

  }

}
