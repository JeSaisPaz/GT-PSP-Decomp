/* GT PSP EBOOT 0x0031dfdc - leaf helper */
#include "p2_b12_00.h"
u32 gen_p2_b12_00_0031dfdc(Arg0Object_298cc2 *value, u32 value2)
{
  u32 result;
  LocalView_p2_b12_00_0031dfdc_tmp2 *object_ptr;
  u32 call_result;
  call_result = 0;
  object_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2_b12_00_0031dfdc_tmp2, value->ptr_60)->voidptr_f4);
  if ((object_ptr->u16_2 & 1) != 0)
  {
    call_result = FUN_73c9_0031d4d8(object_ptr, value2);
    result = FUN_543d_0031d4d8(GT_LOAD_P(LocalView_p2_b12_00_NestedView_0031dfdc_2, value->ptr_5c)->u32_f4, value2);
    call_result = call_result & (call_result ^ result);
  }
  return call_result;
}
