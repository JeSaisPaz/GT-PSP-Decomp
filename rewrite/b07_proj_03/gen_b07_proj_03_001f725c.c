/* GT PSP EBOOT 0x001f725c - leaf helper */
#include "b07_proj_03.h"
void gen_b07_proj_03_001f725c(Arg0Object_1014b4 *object, s32 value2)
{
  Frame_001f725c frame;
  s32 *aux_ptr;
  s32 offset;
  u32 delta;
  object->s32_c = value2;
  if (value2 < 0)
  {
    offset = object->s32_4;
    delta = (offset - object->s32_0) >> 5;
    frame.slot_30 = 0x3f800000;
    frame.slot_20 = 0xffffffff;
    frame.slot_24 = 0x3f800000;
    frame.slot_28 = 0x3f800000;
    frame.slot_2c = 0x3f800000;
    if (delta < 2)
    {
      fn_str_vector_m_fill_insert_0040a3b8(object, offset, 1 - delta, &frame.slot_30);
      offset = object->s32_c;
    }
    else
    {
      FUN_00409bbc(object, object->s32_0 + 0x20, offset);
      offset = object->s32_c;
    }
    FUN_00207050(object->s32_0, offset);
  }
  else
  {
    aux_ptr = FUN_d37e_001f5ca8(value2);
    if (((void *) object) != aux_ptr)
    {
      FUN_0040a654(object, aux_ptr);
    }
    if (((object->s32_4 - object->s32_0) >> 5) == 1)
    {
      FUN_0670_00207050(object->s32_0, object->s32_c);
      object->s32_c = -1;
    }
  }
  return;
}
