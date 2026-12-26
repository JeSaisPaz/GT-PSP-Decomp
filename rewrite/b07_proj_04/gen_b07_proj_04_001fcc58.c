/* GT PSP EBOOT 0x001fcc58 - leaf helper */
#include "b07_proj_04.h"
void gen_b07_proj_04_001fcc58(Arg0Object_52f40b *object, void *value2)
{
  if ((object->s32_110 & 1U) != 0)
  {
    FUN_001a94b8(value2);
  }
  FUN_001659d8(object, value2);
  FUN_001b4980(((void *) object) + 0xe8);
  GT_LOAD_FN(Vcall_001fcc58_1, GT_LOAD_P(Vtable_001fcc58_object, object->ptr_0)->ptr_248)(object, value2);
  FUN_001b47b8(((void *) object) + 0xe8);
  if ((object->s32_110 & 1U) == 0)
  {
    return;
  }
  FUN_001a4eb0(value2);
  return;
}
