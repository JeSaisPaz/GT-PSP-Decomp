/* GT PSP EBOOT 0x001f3cb4 - leaf helper */
#include "b07_proj_03.h"
s32 gen_b07_proj_03_001f3cb4(Arg0Object_7f7645 *object)
{
  s32 offset;
  if (((s8) object->u8_8c) == '\0')
  {
    offset = object->s32_a4;
  }
  else
  {
    offset = GT_LOAD_FN(Vcall_001f3cb4_1, GT_LOAD_P(Vtable_001f3cb4_object, object->ptr_0)->ptr_1c8)(object);
    offset = (offset - object->s32_a4) + (-1);
  }
  return (object->s32_a8 + (offset * 0x40)) + 0x30;
}
