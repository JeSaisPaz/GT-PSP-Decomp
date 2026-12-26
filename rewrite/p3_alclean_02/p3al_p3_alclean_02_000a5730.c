/* GT PSP EBOOT 0x000a5730 - leaf helper */
#include "p3_alclean_02.h"
float p3al_p3_alclean_02_000a5730(Arg0Object_8ce54a *value)
{
  LocalView_p3_alclean_02_000a5730_tmp *object_ptr;
  u32 result;
  u32 call_result;
  float value_f;
  if (GT_LOAD_P(LocalView_p3_alclean_02_000a5730_tmp, value->ptr_8) == 0)
  {
    return 0.0f;
  }
  call_result = value->u32_4;
  object_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p3_alclean_02_000a5730_tmp, value->ptr_8)->voidptr_c);
  result = object_ptr->u32_c;
  object_ptr = FUN_00151300(object_ptr, call_result);
  value_f = FUN_00142c58(gt_fpu_from_bits(object_ptr->u32_54), result, call_result);
  return value_f;
}
