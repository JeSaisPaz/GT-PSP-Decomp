/* GT PSP EBOOT 0x00332170 - leaf helper */
#include "p2r9s_b12_00.h"
s32 p2r9s_p2r9s_b12_00_00332170(Arg0Object_05566f *object, Arg0Object_05566f *object2, s32 value3, u32 value4, u32 value5, u32 value6, u32 value7, u32 value8)
{
  s32 word;
  LocalView_p2r9s_b12_00_00332170_ptr *object_ptr;
  LocalView_p2r9s_b12_00_00332170_ptr2 *item_ptr;
  u32 offset;
  u32 delta;
  u32 distance;
  (void) value4;
  (void) value5;
  (void) value6;
  (void) value7;
  if (value3 == 0)
  {
    return 0;
  }
  offset = (u32) object->u8_0;
  object_ptr = (void *) object;
  item_ptr = (void *) object2;
  word = value3 + (-5);
  distance = value8;
  if ((value3 + (-5)) < 0)
  {
    value3 = value3 + (-1);
  }
  else
  {
    do
    {
      value3 = word;
      delta = (u32) item_ptr->u8_0;
      if (value8 != distance)
        goto label_1;
      value8 = (u32) object_ptr->u8_1;
      distance = (u32) item_ptr->u8_1;
      if (offset != delta)
        goto label_2;
      offset = (u32) object_ptr->u8_2;
      object = ((void *) object_ptr) + 4;
      delta = (u32) item_ptr->u8_2;
      if (value8 != distance)
        goto label_1;
      value8 = (u32) object_ptr->u8_3;
      object2 = ((void *) item_ptr) + 4;
      distance = (u32) item_ptr->u8_3;
      if (offset != delta)
        goto label_2;
      offset = (u32) object->u8_0;
      object_ptr = (void *) object;
      item_ptr = (void *) object2;
      word = value3 + (-4);
    }
    while ((-1) < (value3 + (-4)));
    if (value8 != distance)
      goto label_1;
  }
  delta = (u32) object2->u8_0;
  if (value3 != 0)
  {
    value8 = (u32) object->u8_1;
    distance = (u32) object2->u8_1;
    if (offset == delta)
    {
      if ((value3 != 1) && ((offset = (u32) object->u8_2, value8 == distance)))
      {
        delta = (u32) object2->u8_2;
        if ((value3 == 2) || ((value8 = (u32) object->u8_3, offset != delta)))
          goto label_2;
        distance = (u32) object2->u8_3;
      }
      label_1:
      return value8 - distance;

    }
  }
  label_2:
  return offset - delta;

}
