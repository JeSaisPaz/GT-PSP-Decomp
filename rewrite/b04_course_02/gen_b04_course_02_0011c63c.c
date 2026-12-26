/* GT PSP EBOOT 0x0011c63c - leaf helper */
#include "b04_course_02.h"
float gen_b04_course_02_0011c63c(Arg0Object_1db263 *value)
{
  float value_f;
  s32 state;
  LocalView_b04_course_02_0011c63c_ptr *object_ptr;
  float scale_f;
  float ratio_f;
  float factor_f;
  s32 status;
  s32 mode;
  if ((gen_u8_004ee888 == '\0') && ((state = FUN_0036041c(gen_arrs8_004ee888), state != 0)))
  {
    gen_data_004ee89c = 1.0471976f;
    FUN_00360494(gen_arru8_004ee888);
  }
  object_ptr = FUN_7699_001220ec(value->u32_8);
  status = GT_LOAD_FN(Vcall_0011c63c_1, GT_LOAD_P(Vtable_0011c63c_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr, 8);
  factor_f = 0.0f;
  if (status != 0)
  {
    factor_f = gen_data_004ee89c;
  }
  mode = GT_LOAD_FN(Vcall_0011c63c_1, GT_LOAD_P(Vtable_0011c63c_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr, 0x10);
  value_f = gen_data_004ee89c;
  if (mode != 0)
  {
    factor_f = GenNegF(gen_data_004ee89c);
  }
  scale_f = GT_LOAD_FN(Vcall_0011c63c_2_f, GT_LOAD_P(Vtable_0011c63c_ptr, object_ptr->ptr_0)->ptr_10)(object_ptr);
  ratio_f = GT_LOAD_FN(Vcall_0011c63c_2, GT_LOAD_P(Vtable_0011c63c_ptr, object_ptr->ptr_0)->ptr_14)(object_ptr);
  return FUN_0011c2a0(scale_f, GenNegF(value_f), factor_f, ratio_f);
}
