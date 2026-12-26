/* GT PSP EBOOT 0x0031dd04 - leaf helper */
#include "p2_b12_00.h"
u64 gen_p2_b12_00_0031dd04(Arg0Object_16ce75 *value, u32 value2)
{
  LocalView_p2_b12_00_0031dd04_tmp *object_ptr;
  u64 result;
  u64 call_result;
  result = 0;
  object_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2_b12_00_0031dd04_tmp, value->ptr_60)->voidptr_f4);
  if ((object_ptr->u16_2 & 2) != 0)
  {
    result = FUN_0031d52c(GT_LOAD_P(void, *(GT_PTR32(void) *) (GT_LOAD_P(u8, *(GT_PTR32(u8) *) ((u8 *) value + 0x5c)) + 0xf4)), value2);
    call_result = FUN_0031d52c(object_ptr, value2);
    result = (result ^ call_result) & result;
  }
  return result;
}
