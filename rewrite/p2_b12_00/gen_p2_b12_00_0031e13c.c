/* GT PSP EBOOT 0x0031e13c - leaf helper */
#include "p2_b12_00.h"
u32 gen_p2_b12_00_0031e13c(Arg0Object_240371 *value, u32 value2)
{
  u8 result;
  u8 call_result;
  LocalView_p2_b12_00_0031e13c_tmp *object_ptr;
  u8 word;
  word = 0;
  object_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2_b12_00_0031e13c_tmp, value->ptr_60)->voidptr_f4);
  if ((object_ptr->u16_2 & 1) != 0)
  {
    result = FUN_73c9_0031d410(object_ptr, value2);
    call_result = FUN_2dd3_0031d410(GT_LOAD_P(LocalView_p2_b12_00_NestedView_0031e13c_2, value->ptr_5c)->u32_f4, value2);
    word = (result & (result ^ call_result)) != 0;
  }
  return (u8) (word);
}
