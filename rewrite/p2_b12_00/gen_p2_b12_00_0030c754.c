/* GT PSP EBOOT 0x0030c754 - leaf helper */
#include "p2_b12_00.h"
float gen_p2_b12_00_0030c754(void)
{
  LocalView_p2_b12_00_0030c754_ptr *object_ptr;
  float value_f;
  float scale_f;
  float ratio_f;
  scale_f = 0.0f;
  ratio_f = 0.0f;
  FUN_00330888(gen_arru8_00543468);
  for (object_ptr = (LocalView_p2_b12_00_0030c754_ptr *) GT_LOAD_P(void, gen_ptr_00543460); object_ptr != 0; object_ptr = GT_LOAD_P(LocalView_p2_b12_00_0030c754_ptr, object_ptr->ptr_8))
  {
    ratio_f = GenAddF(ratio_f, 1.0f);
    value_f = (float) GT_LOAD_FN(Vcall_0030c754_1, GT_LOAD_P(Vtable_0030c754_obj1, ((LocalView_p2_b12_00_0030c754_obj1 *) GT_LOAD_P(void, object_ptr->voidptr_0))->ptr_0)->ptr_38)(((LocalView_p2_b12_00_0030c754_obj1 *) GT_LOAD_P(void, object_ptr->voidptr_0)));
    scale_f = GenAddF(scale_f, value_f);
  }

  FUN_00330b24(gen_arru32_00543468);
  value_f = 1.0f;
  if (ratio_f != 0.0f)
  {
    value_f = GenDivF(scale_f, ratio_f);
  }
  return value_f;
}
