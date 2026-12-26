/* GT PSP EBOOT 0x0031df48 - leaf helper */
#include "p2_b12_00.h"
u64 gen_p2_b12_00_0031df48(Arg0Object_1f940c *value, u32 value2)
{
  LocalView_p2_b12_00_0031df48_tmp *object_ptr;
  u64 result;
  u64 call_result;
  result = 0;
  object_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2_b12_00_0031df48_tmp, value->ptr_60)->voidptr_f4);
  if ((object_ptr->u16_2 & 1) != 0)
  {
    result = FUN_b144_0031d52c(object_ptr, value2);
    call_result = FUN_a177_0031d52c(GT_LOAD_P(LocalView_p2_b12_00_NestedView_0031df48_2, value->ptr_5c)->u32_f4, value2);
    result = (result ^ call_result) & result;
  }
  return result;
}
