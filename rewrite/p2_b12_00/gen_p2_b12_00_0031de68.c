/* GT PSP EBOOT 0x0031de68 - leaf helper */
#include "p2_b12_00.h"
u32 gen_p2_b12_00_0031de68(Arg0Object_b6e545 *value, u32 value2)
{
  u32 result;
  u32 call_result;
  LocalView_p2_b12_00_0031de68_tmp3 *object_ptr;
  object_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2_b12_00_0031de68_tmp3, value->ptr_60)->voidptr_f4);
  call_result = 0;
  if ((object_ptr->u16_2 & 2) != 0)
  {
    call_result = FUN_0031d484(GT_LOAD_P(void, *(GT_PTR32(void) *) (GT_LOAD_P(u8, *(GT_PTR32(u8) *) ((u8 *) value + 0x5c)) + 0xf4)), value2);
    result = FUN_0031d484(object_ptr, value2);
    call_result = call_result & (result ^ call_result);
  }
  return call_result;
}
