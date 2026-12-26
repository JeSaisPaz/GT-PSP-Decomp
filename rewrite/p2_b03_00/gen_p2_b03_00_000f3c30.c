/* GT PSP EBOOT 0x000f3c30 - leaf helper */
#include "p2_b03_00.h"
void gen_p2_b03_00_000f3c30(Arg0Object_355d9d *value, Arg1Object_c4fdad *value2)
{
  LocalView_p2_b03_00_000f3c30_ptr *object_ptr;
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  float weight_f;
  float delta_f;
  float time_f;
  weight_f = value->f32_44;
  delta_f = value->f32_3c;
  ratio_f = value->f32_40;
  value_f = value->f32_48;
  factor_f = GenMulF(GenMulF(weight_f, 3.0f), value2->f32_120);
  object_ptr = FUN_003510e0(0x60);
  scale_f = GenSubF(delta_f, factor_f);
  time_f = GenAddF(delta_f, factor_f);
  object_ptr->f32_c = time_f;
  object_ptr->f32_10 = GenSubF(ratio_f, factor_f);
  object_ptr->f32_14 = weight_f;
  object_ptr->f32_8 = value_f;
  object_ptr->f32_28 = GenSubF(ratio_f, factor_f);
  object_ptr->f32_2c = weight_f;
  object_ptr->f32_24 = scale_f;
  object_ptr->u32_0 = 0x3d000000;
  object_ptr->f32_3c = time_f;
  object_ptr->f32_44 = weight_f;
  object_ptr->f32_40 = GenAddF(ratio_f, factor_f);
  object_ptr->u32_4 = 0x3d000000;
  object_ptr->u32_18 = 0x3f780000;
  object_ptr->f32_20 = value_f;
  object_ptr->u32_1c = 0x3d000000;
  object_ptr->f32_38 = value_f;
  object_ptr->u32_30 = 0x3d000000;
  object_ptr->f32_5c = weight_f;
  object_ptr->u32_34 = 0x3f780000;
  object_ptr->f32_54 = scale_f;
  object_ptr->f32_58 = GenAddF(ratio_f, factor_f);
  object_ptr->f32_50 = value_f;
  object_ptr->u32_48 = 0x3f780000;
  object_ptr->u32_4c = 0x3f780000;
  FUN_003515f8(object_ptr);
  FUN_003516a0(0, 0, 0x103, 0, 3, 0x103);
  FUN_00351588(4, 4);
  return;
}
