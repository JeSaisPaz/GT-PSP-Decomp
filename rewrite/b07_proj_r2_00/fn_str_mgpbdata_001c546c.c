/* GT PSP EBOOT 0x001c546c - leaf helper */
#include "b07_proj_r2_00.h"
void fn_str_mgpbdata_001c546c(Arg0Object_6f1851 *value)
{
  LocalView_b07_proj_r2_00_001c546c_tmp *object_ptr;
  s32 state;
  void *aux_ptr;
  aux_ptr = ((void *) value) + 0x4c;
  FUN_003304e0(gen_arru8_004f0e98);
  for (object_ptr = GT_LOAD_P(LocalView_b07_proj_r2_00_001c546c_tmp, value->ptr_54); object_ptr != aux_ptr; object_ptr = FUN_91c7_0035b100(object_ptr))
  {
    state = object_ptr->s32_14;
    if (state == 0)
    {
      FUN_00257b7c(gen_str_004a238c);
    }
    FUN_a7cb_001ecafc(state);
  }

  FUN_003fdc34(((void *) value) + 0x48, value->u32_50);
  GT_STORE_P(value->ptr_58 , aux_ptr);
  value->u32_5c = 0;
  GT_STORE_P(value->ptr_54 , aux_ptr);
  value->u32_50 = 0;
  FUN_0033057c(gen_arru8_004f0e98);
  return;
}
