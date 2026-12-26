/* GT PSP EBOOT 0x001d1bd0 - leaf helper */
#include "b07_proj_r2_01.h"
void *gen_b07_proj_r2_01_001d1bd0(Arg0Object_a3ea01 *value)
{
  void *aux_ptr;
  void *temp_ptr;
  aux_ptr = 0;
  if ((((GT_LOAD_P(LocalView_b07_proj_r2_01_NestedView_001d1bd0_1, value->ptr_24) != 0) && (GT_LOAD_P(LocalView_b07_proj_r2_01_NestedView_001d1bd0_1, value->ptr_24)->s32_4 != 0)) && ((temp_ptr = GT_LOAD_P(LocalView_b07_proj_r2_01_NestedView_001d1bd0_1, value->ptr_24), temp_ptr != 0))) && ((aux_ptr = FUN_0019f130(temp_ptr), aux_ptr == 0)))
  {
    aux_ptr = temp_ptr;
  }
  return aux_ptr;
}
