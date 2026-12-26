/* GT PSP EBOOT 0x0020b16c - leaf helper */
#include "p2_b08_00.h"
void gen_p2_b08_00_0020b16c(Arg0Object_c21972 *object, u32 value2)
{
  u8 result;
  FnPtr_0020b16c_ptr word;
  word = GT_LOAD_FN(FnPtr_0020b16c_ptr, GT_LOAD_P(Vtable_0020b16c_object, object->ptr_0)->ptr_1a8);
  result = GT_LOAD_FN(Vcall_0020b16c_1, GT_LOAD_P(Vtable_0020b16c_object, object->ptr_0)->ptr_1a4)(object, value2);
  (*word)(object, result ^ 1);
  return;
}
