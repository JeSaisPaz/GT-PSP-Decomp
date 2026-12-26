/* GT PSP EBOOT 0x001f2270 - leaf helper */
#include "b07_proj_03.h"
void gen_b07_proj_03_001f2270(Arg0Object_fdda4b *object)
{
  u32 result;
  if ((object->s32_60 & 0x200U) == 0)
  {
    return;
  }
  result = FUN_73c9_0020b8c8(object);
  FUN_001f2218(object, result);
  GT_LOAD_FN(Vcall_001f2270_1, GT_LOAD_P(Vtable_001f2270_object, object->ptr_0)->ptr_1a8)(object, 0);
  GT_LOAD_FN(Vcall_001f2270_2, GT_LOAD_P(Vtable_001f2270_object, object->ptr_0)->ptr_1a0)(object);
  GT_LOAD_FN(Vcall_001f2270_1, GT_LOAD_P(Vtable_001f2270_object, object->ptr_0)->ptr_1a8)(object, 1);
  return;
}
