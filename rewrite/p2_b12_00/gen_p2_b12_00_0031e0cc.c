/* GT PSP EBOOT 0x0031e0cc - leaf helper */
#include "p2_b12_00.h"
u32 gen_p2_b12_00_0031e0cc(Arg0Object_f48545 *value, u32 value2)
{
  u8 result;
  u8 call_result;
  LocalView_p2_b12_00_0031e0cc_tmp *object_ptr;
  result = 0;
  object_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2_b12_00_0031e0cc_tmp, value->ptr_60)->voidptr_f4);
  if ((object_ptr->u16_2 & 1) != 0)
  {
    result = FUN_77e4_0031d458(object_ptr, value2);
    call_result = FUN_4f6f_0031d458(gt_ptr_from_u32(GT_LOAD_P(LocalView_p2_b12_00_NestedView_0031e0cc_2, value->ptr_5c)->u32_f4), value2);
    result = (result ^ call_result) & result;
  }
  return (u8) (result);
}
