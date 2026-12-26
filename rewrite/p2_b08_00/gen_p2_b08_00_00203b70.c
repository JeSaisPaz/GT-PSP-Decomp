/* GT PSP EBOOT 0x00203b70 - leaf helper */
#include "p2_b08_00.h"
void gen_p2_b08_00_00203b70(Arg0Object_a54f13 *value, Arg1Object_a7acb4 *object2)
{
  void *aux_ptr;
  float value_f;
  float scale_f;
  void *temp_ptr;
  float ratio_f;
  if ((value->u32_1a0 & 2) == 0)
  {
    return;
  }
  value_f = (float) FUN_001a4bf4(object2);
  FUN_001a4c0c(GenMulF(value_f, value_f), object2);
  aux_ptr = FUN_001a4b20(object2);
  FUN_001bfda8(value->f32_150, value->f32_154, aux_ptr);
  if (((value->u32_1a0 & 0x10) != 0) && ((scale_f = (float) FUN_001a4bf4(object2), !((scale_f) < (1.0f)))))
  {
    GT_LOAD_FN(Vcall_00203b70_1, GT_LOAD_P(Vtable_00203b70_object2, object2->ptr_0)->ptr_150)(object2);
  }
  GT_LOAD_FN(Vcall_00203b70_2, GT_LOAD_P(Vtable_00203b70_object2, object2->ptr_0)->ptr_110)(object2, 0);
  FUN_002036b4(value->f32_158, value, object2, ((void *) value) + 0x160, ((void *) value) + 0x180);
  GT_LOAD_FN(Vcall_00203b70_1, GT_LOAD_P(Vtable_00203b70_object2, object2->ptr_0)->ptr_114)(object2);
  if (((value->u32_1a0 & 0x10) != 0) && ((ratio_f = (float) FUN_001a4bf4(object2), !((ratio_f) < (1.0f)))))
  {
    GT_LOAD_FN(Vcall_00203b70_1, GT_LOAD_P(Vtable_00203b70_object2, object2->ptr_0)->ptr_154)(object2);
  }
  temp_ptr = FUN_001a4b20(object2);
  FUN_7950_001bfda8(GenNegF(value->f32_150), GenNegF(value->f32_154), temp_ptr);
  FUN_001a4c0c(value_f, object2);
  return;
}
