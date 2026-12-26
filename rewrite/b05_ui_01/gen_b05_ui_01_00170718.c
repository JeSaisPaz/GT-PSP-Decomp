/* GT PSP EBOOT 0x00170718 - leaf helper */
#include "b05_ui_01.h"
s32 gen_b05_ui_01_00170718(Arg0Object_575d7f *object)
{
  s32 offset;
  if (((s8) object->u8_8c) == '\0')
  {
    offset = object->s32_a4;
  }
  else
  {
    offset = GT_LOAD_FN(Vcall_00170718_1, GT_LOAD_P(Vtable_00170718_object, object->ptr_0)->ptr_1c8)(object);
    offset = (offset - object->s32_a4) + (-1);
  }
  return (object->s32_a8 + (offset * 0x30)) + 0x28;
}
