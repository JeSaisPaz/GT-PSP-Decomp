/* GT PSP EBOOT 0x0031de00 - leaf helper */
#include "p2_b12_00.h"
u32 gen_p2_b12_00_0031de00(Arg0Object_dbd9d9 *value, u32 value2)
{
  u8 result;
  u8 call_result;
  LocalView_p2_b12_00_0031de00_tmp *object_ptr;
  result = 0;
  object_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2_b12_00_0031de00_tmp, value->ptr_60)->voidptr_f4);
  if ((object_ptr->u16_2 & 2) != 0)
  {
    result = FUN_0031d458(GT_LOAD_P(void, *(GT_PTR32(void) *) (GT_LOAD_P(u8, *(GT_PTR32(u8) *) ((u8 *) value + 0x5c)) + 0xf4)), value2);
    call_result = FUN_0031d458(object_ptr, value2);
    result = (result ^ call_result) & result;
  }
  return (u8) (result);
}
