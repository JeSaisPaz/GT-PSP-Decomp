/* GT PSP EBOOT 0x0012232c - leaf helper */
#include "p2r9s_b04_00.h"
void *p2r9s_p2r9s_b04_00_0012232c(Arg0Object_11ce89 *object, u32 value2)
{
  if (object->s32_4 != 0)
  {
    p2r9s_p2r9s_b04_00_0012232c(GT_LOAD_P(void, object->voidptr_4), value2);
  }
  return GT_LOAD_FN(Vcall_0012232c_1, GT_LOAD_P(Vtable_0012232c_object, object->ptr_0)->ptr_10)(object, value2);
}
