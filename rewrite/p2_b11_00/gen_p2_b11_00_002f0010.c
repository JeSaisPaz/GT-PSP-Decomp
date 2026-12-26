/* GT PSP EBOOT 0x002f0010 - leaf helper */
#include "p2_b11_00.h"
float gen_p2_b11_00_002f0010(Arg0Object_ac3f5c *value, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10)
{
  Vtable_002f0010_tmp *object_ptr;
  u32 result;
  if (GT_LOAD_P(LocalView_p2_b11_00_NestedView_002f0010_1, value->ptr_4) == 0)
  {
    if (GT_LOAD_P(LocalView_p2_b11_00_NestedView_002f0010_1, value->ptr_8) == 0)
    {
      return gt_fpu_from_bits(0x45abe000);
    }
    object_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2_b11_00_NestedView_002f0010_1, value->ptr_8)->voidptr_0);
  }
  else
  {
    object_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2_b11_00_NestedView_002f0010_1, value->ptr_4)->voidptr_0);
  }
  result = gt_fpu_bits(GT_LOAD_FN(Vcall_002f0010_1, object_ptr->ptr_28)((GT_LOAD_P(LocalView_p2_b11_00_NestedView_002f0010_1, value->ptr_4) != 0) ? GT_LOAD_P(LocalView_p2_b11_00_NestedView_002f0010_1, value->ptr_4) : GT_LOAD_P(LocalView_p2_b11_00_NestedView_002f0010_1, value->ptr_8), gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7, fvalue8, fvalue9, fvalue10));
  return gt_fpu_from_bits(result);
}
