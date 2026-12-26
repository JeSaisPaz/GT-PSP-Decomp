/* GT PSP EBOOT 0x0020b514 - leaf helper */
#include "p2_b08_00.h"
void gen_p2_b08_00_0020b514(Arg0Object_077d05 *object, u32 value2)
{
  s32 state;
  state = GT_LOAD_FN(Vcall_0020b514_1, GT_LOAD_P(Vtable_0020b514_object, object->ptr_0)->ptr_1ac)(object, value2);
  if (state == 0)
  {
    return;
  }
  GT_LOAD_FN(Vcall_0020b514_2, GT_LOAD_P(Vtable_0020b514_object, object->ptr_0)->ptr_1b8)(object);
  return;
}
