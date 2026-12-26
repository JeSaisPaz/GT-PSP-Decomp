/* GT PSP EBOOT 0x0010d594 - leaf helper */
#include "b04_course_r2_00.h"
Arg0Object_5f8e73 *gen_b04_course_r2_00_0010d594(Arg0Object_5f8e73 *object, Arg1Object_2566a1 *value2)
{
  u8 word;
  u32 offset;
  u8 value;
  Arg0Object_5f8e73 *object_ptr;
  void *aux_ptr;
  s32 delta;
  s32 state;
  u32 status;
  offset = (u32) value2->u8_1ac;
  status = offset + 1;
  value = (u8) status;
  if (0x80 < ((s32) status))
  {
    status = 0x80;
    value = 0x80;
    offset = 0x7f;
  }
  value2->u8_1ac = value;
  object->u32_0 = 0;
  object->u32_4 = 0;
  object->u32_8 = 0;
  value2 = ((void *) value2) + ((s32) (offset * 0xc));
  aux_ptr = ((void *) value2) + 0x1b0;
  delta = 0;
  state = offset + 1;
  object_ptr = ((void *) value2) + 0x1bc;
  do
  {
    FUN_6769_00346a34(object, object, aux_ptr);
    word = ((s32) offset) < 0x7f;
    delta = delta + 1;
    aux_ptr = ((u8 *) aux_ptr) + (-0xc);
    offset = offset - 1;
    if (word)
    {
      object_ptr->u32_0 = ((u32 *) object_ptr)[-3];
      object_ptr->u32_4 = ((u32 *) object_ptr)[-2];
      object_ptr->u32_8 = ((u32 *) object_ptr)[-1];
    }
    object_ptr = ((void *) object_ptr) + (-12);
  }
  while (state != delta);
  FUN_003465e8(GenDivF(1.0f, (float) status), object);
  return object;
}
