/* GT PSP EBOOT 0x00200f44 - leaf helper */
#include "p2_b08_00.h"
s32 gen_p2_b08_00_00200f44(Arg0Object_a21301 *object)
{
  s32 offset;
  if (((s8) object->u8_8c) == '\0')
  {
    offset = object->s32_a4;
  }
  else
  {
    offset = GT_LOAD_FN(Vcall_00200f44_1, GT_LOAD_P(Vtable_00200f44_object, object->ptr_0)->ptr_1c8)(object);
    offset = (offset - object->s32_a4) + (-1);
  }
  return (object->s32_a8 + (offset * 0x60)) + 0x40;
}
