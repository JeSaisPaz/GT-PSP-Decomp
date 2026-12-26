/* GT PSP EBOOT 0x001bb39c - leaf helper */
#include "p2_b06_01.h"
void gen_p2_b06_01_001bb39c(Arg0Object_a3aa0f *value, u32 value2_word)
{
  u8 value2 = (u8) value2_word;
  LocalView_p2_b06_01_001bb39c_ptr *object_ptr;
  FUN_003304e0(((void *) value) + 0x2b0);
  object_ptr = GT_LOAD_P(LocalView_p2_b06_01_001bb39c_ptr, value->ptr_264);
  if (object_ptr != 0)
  {
    GT_LOAD_FN(Vcall_001bb39c_1, GT_LOAD_P(Vtable_001bb39c_ptr, object_ptr->ptr_0)->ptr_60)(object_ptr, value2);
  }
  FUN_0033057c(((void *) value) + 0x2b0);
  return;
}
