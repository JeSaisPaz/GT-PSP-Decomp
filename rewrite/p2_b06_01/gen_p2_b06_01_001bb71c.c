/* GT PSP EBOOT 0x001bb71c - leaf helper */
#include "p2_b06_01.h"
void gen_p2_b06_01_001bb71c(Arg0Object_a160d7 *value, u32 value2)
{
  LocalView_p2_b06_01_001bb71c_ptr *object_ptr;
  FUN_003304e0(((void *) value) + 0x2b0);
  object_ptr = GT_LOAD_P(LocalView_p2_b06_01_001bb71c_ptr, value->ptr_264);
  if (object_ptr == 0)
  {
    FUN_00257b7c(gen_str_004a1ea4);
  }
  GT_LOAD_FN(Vcall_001bb71c_1, GT_LOAD_P(Vtable_001bb71c_ptr, object_ptr->ptr_0)->ptr_78)(object_ptr, value2);
  FUN_0033057c(((void *) value) + 0x2b0);
  return;
}
