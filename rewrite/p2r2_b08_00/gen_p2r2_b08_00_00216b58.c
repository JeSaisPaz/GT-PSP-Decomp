/* GT PSP EBOOT 0x00216b58 - leaf helper */
#include "p2r2_b08_00.h"
u32 gen_p2r2_b08_00_00216b58(float value_float, Arg1Object_4748a4 *value2)
{
  LocalView_p2r2_b08_00_00216b58_ptr *object_ptr;
  u32 result;
  s32 state;
  object_ptr = FUN_d37e_00216a6c(gt_u32_from_ptr(value2));
  if (object_ptr == 0)
  {
    return gt_u32_from_ptr(object_ptr);
  }
  if (value2->s32_90 == 0)
  {
    result = FUN_00258b28();
    value2->u32_90 = result;
  }
  state = FUN_00316844();
  if (state == 0)
  {
    GT_LOAD_FN(Vcall_00216b58_1, GT_LOAD_P(Vtable_00216b58_ptr, object_ptr->ptr_0)->ptr_114)(object_ptr);
    FUN_00179118(object_ptr);
    GT_LOAD_FN(Vcall_00216b58_2, GT_LOAD_P(Vtable_00216b58_ptr, object_ptr->ptr_0)->ptr_118)(value_float, object_ptr);
  }
  return FUN_00173e1c(object_ptr);
}
