/* GT PSP EBOOT 0x0031dd90 - leaf helper */
#include "p2_b12_00.h"
u32 gen_p2_b12_00_0031dd90(Arg0Object_bb534d *value, u32 value2)
{
  u8 result;
  u8 call_result;
  u8 word;
  LocalView_p2_b12_00_0031dd90_tmp *object_ptr;
  word = 0;
  object_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2_b12_00_0031dd90_tmp, value->ptr_60)->voidptr_f4);
  if ((object_ptr->u16_2 & 2) != 0)
  {
    result = FUN_0031d410(GT_LOAD_P(void, *(GT_PTR32(void) *) (GT_LOAD_P(u8, *(GT_PTR32(u8) *) ((u8 *) value + 0x5c)) + 0xf4)), value2);
    call_result = FUN_0031d410(object_ptr, value2);
    word = (result & (call_result ^ result)) != 0;
  }
  return (u8) (word);
}
