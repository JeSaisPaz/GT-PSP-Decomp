/* GT PSP EBOOT 0x001709a4 - leaf helper */
#include "b05_ui_01.h"
s32 gen_b05_ui_01_001709a4(Arg0Object_810fa8 *object)
{
  s32 offset;
  if (((s8) object->u8_8c) == '\0')
  {
    offset = object->s32_a4;
  }
  else
  {
    offset = GT_LOAD_FN(Vcall_001709a4_1, GT_LOAD_P(Vtable_001709a4_object, object->ptr_0)->ptr_1c8)(object);
    offset = (offset - object->s32_a4) + (-1);
  }
  return (object->s32_a8 + (offset * 0x30)) + 0x20;
}
