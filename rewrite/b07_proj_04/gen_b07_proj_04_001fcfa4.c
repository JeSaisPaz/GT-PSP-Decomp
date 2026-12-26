/* GT PSP EBOOT 0x001fcfa4 - leaf helper */
#include "b07_proj_04.h"
void gen_b07_proj_04_001fcfa4(Arg0Object_64b647 *object, u32 value2)
{
  FUN_001620a0(object, value2);
  object->s32_e4 = (object->s32_e4 & 0xffffff7fU) | (((u32) (object->s32_108 != 0)) << 7);
  FUN_001b4980(((void *) object) + 0xe8);
  GT_LOAD_FN(Vcall_001fcfa4_1, GT_LOAD_P(Vtable_001fcfa4_object, object->ptr_0)->ptr_244)(object, value2);
  FUN_001b47b8(((void *) object) + 0xe8);
  return;
}
