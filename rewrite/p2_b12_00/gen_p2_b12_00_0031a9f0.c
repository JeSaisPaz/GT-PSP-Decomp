/* GT PSP EBOOT 0x0031a9f0 - leaf helper */
#include "p2_b12_00.h"
void gen_p2_b12_00_0031a9f0(Arg0Object_4ffb69 *object)
{
  if (object->s32_8 != 0)
  {
    thunk_FUN_5ca4_0035dfc0(object->s32_8);
  }
  object = GT_LOAD_P(void, object->voidptr_0);
  if (object == 0)
  {
    return;
  }
  GT_LOAD_FN(Vcall_0031a9f0_1, GT_LOAD_P(Vtable_0031a9f0_object, object->ptr_0)->ptr_4)(object);
  return;
}
