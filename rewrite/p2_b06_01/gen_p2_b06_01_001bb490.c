/* GT PSP EBOOT 0x001bb490 - leaf helper */
#include "p2_b06_01.h"
u32 gen_p2_b06_01_001bb490(Arg0Object_f0781f *value)
{
  s32 state;
  LocalView_p2_b06_01_001bb490_ptr *object_ptr;
  u32 word;
  FUN_003304e0(((void *) value) + 0x2b0);
  object_ptr = GT_LOAD_P(LocalView_p2_b06_01_001bb490_ptr, value->ptr_264);
  word = 1;
  if ((object_ptr == 0) || ((state = GT_LOAD_FN(Vcall_001bb490_1, GT_LOAD_P(Vtable_001bb490_ptr, object_ptr->ptr_0)->ptr_64)(object_ptr), state == 0)))
  {
    word = 0;
  }
  FUN_0033057c(((void *) value) + 0x2b0);
  return word;
}
