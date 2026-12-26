/* GT PSP EBOOT 0x001b6420 - leaf helper */
#include "p2_b06_01.h"
void gen_p2_b06_01_001b6420(Arg0Object_695d95 *object, Arg1Object_3beef2 *object2)
{
  s32 state;
  u32 result;
  FnPtr_001b6420_ptr word;
  s32 status;
  state = GT_LOAD_FN(Vcall_001b6420_1, GT_LOAD_P(Vtable_001b6420_object, object->ptr_0)->ptr_178)(object, 0);
  if (state != 0)
  {
    word = GT_LOAD_FN(FnPtr_001b6420_ptr, GT_LOAD_P(Vtable_001b6420_object2, object2->ptr_0)->ptr_17c);
    result = GT_LOAD_FN(Vcall_001b6420_1, GT_LOAD_P(Vtable_001b6420_object, object->ptr_0)->ptr_178)(object, 0);
    (*word)(object2, result);
  }
  status = GT_LOAD_FN(Vcall_001b6420_1, GT_LOAD_P(Vtable_001b6420_object, object->ptr_0)->ptr_16c)(object, 0);
  if (status == 0)
  {
    return;
  }
  word = GT_LOAD_FN(FnPtr_001b6420_ptr, GT_LOAD_P(Vtable_001b6420_object2, object2->ptr_0)->ptr_170);
  result = GT_LOAD_FN(Vcall_001b6420_1, GT_LOAD_P(Vtable_001b6420_object, object->ptr_0)->ptr_16c)(object, *((u32 *) (((void *) object2) + 0x0)));
  (*word)(object2, result);
  return;
}
