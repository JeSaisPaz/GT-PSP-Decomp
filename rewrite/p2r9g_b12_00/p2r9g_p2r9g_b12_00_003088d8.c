/* GT PSP EBOOT 0x003088d8 - leaf helper */
#include "p2r9g_b12_00.h"
void *p2r9g_p2r9g_b12_00_003088d8(Arg0Object_73622e *value, u32 value2, void *value3, u32 value4, u32 value5)
{
  void *temp_ptr;
  FUN_00308778(value);
  temp_ptr = gt_ptr_from_u32(FUN_0030aa48(((void *) value) + 0x20, value2));
  GT_STORE_P(value->ptr_8 , (void *) temp_ptr);
  if (temp_ptr == 0)
  {
    value->u32_4 = 2;
    temp_ptr = gt_ptr_from_u32(0xffffffff);
  }
  else
  {
    GT_STORE_P(((LocalView_p2r9g_b12_00_003088d8_tmp *) temp_ptr)->ptr_54 , (void *) value);
    FUN_00309e84(GT_LOAD_P(LocalView_p2r9g_b12_00_NestedView_003088d8_1, value->ptr_8), value3);
    GT_LOAD_P(LocalView_p2r9g_b12_00_NestedView_003088d8_1, value->ptr_8)->u32_7c = value4;
    GT_LOAD_P(LocalView_p2r9g_b12_00_NestedView_003088d8_1, value->ptr_8)->u32_94 = value5;
    FUN_00309f0c(GT_LOAD_P(LocalView_p2r9g_b12_00_NestedView_003088d8_1, value->ptr_8));
    temp_ptr = (void *) FUN_00308880(value);
    if ((s32) gt_u32_from_ptr(temp_ptr) < 0)
    {
      FUN_00308358(value);
      return temp_ptr;
    }
  }
  return temp_ptr;
}
