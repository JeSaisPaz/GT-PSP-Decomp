/* GT PSP EBOOT 0x002011a4 - leaf helper */
#include "p2_b08_00.h"
s32 gen_p2_b08_00_002011a4(Arg0Object_473b6d *object)
{
  s32 offset;
  if (((s8) object->u8_8c) == '\0')
  {
    offset = object->s32_a4;
  }
  else
  {
    offset = GT_LOAD_FN(Vcall_002011a4_1, GT_LOAD_P(Vtable_002011a4_object, object->ptr_0)->ptr_1c8)(object);
    offset = (offset - object->s32_a4) + (-1);
  }
  return (object->s32_a8 + (offset * 0x60)) + 0x20;
}
