/* GT PSP EBOOT 0x003f6134 - leaf helper */
#include "p2r5_b15_01.h"
u32 *p2r5_p2r5_b15_01_003f6134(Arg5Object_cd63f9 *object, Arg5Object_cd63f9 *object2, u32 *object3, s32 value4, s32 value5, Arg5Object_cd63f9 *object6, s32 value7)
{
  u32 word;
  Arg5Object_cd63f9 *object_ptr;
  s32 offset;
  Arg5Object_cd63f9 *item_ptr;
  s32 delta;
  if ((value5 < value4) && (value5 <= value7))
  {
    delta = (((u8 *) object3) - ((u8 *) object2)) >> 3;
    item_ptr = object6;
    if (0 < delta)
    {
      offset = 0;
      object_ptr = object2;
      do
      {
        word = object_ptr->u32_4;
        offset = offset + 1;
        item_ptr->u32_0 = object_ptr->u32_0;
        object_ptr = ((void *) object_ptr) + 8;
        item_ptr->u32_4 = word;
        item_ptr = ((void *) item_ptr) + 8;
      }
      while (delta != offset);
    }
    delta = (((u8 *) object2) - ((u8 *) object)) >> 3;
    if (0 < delta)
    {
      offset = 0;
      do
      {
        word = ((u32 *) object2)[-1];
        offset = offset + 1;
        object3[-2] = ((u32 *) object2)[-2];
        object3[-1] = word;
        object2 = ((void *) object2) + (-8);
        object3 = (u32 *) (((u8 *) object3) + (-8));
      }
      while (delta != offset);
    }
    offset = (((u8 *) item_ptr) - ((u8 *) object6)) >> 3;
    delta = 0;
    object3 = (void *) object;
    if (0 < offset)
    {
      do
      {
        word = object6->u32_4;
        delta = delta + 1;
        object->u32_0 = object6->u32_0;
        object6 = ((void *) object6) + 8;
        object->u32_4 = word;
        object = ((void *) object) + 8;
        object3 = (void *) object;
      }
      while (offset != delta);
    }
  }
  else
    if (value7 < value4)
  {
    FUN_003f55f0(object, object2, object3);
    object3 = (u32 *) (((u8 *) object) + ((((u8 *) object3) - ((u8 *) object2)) & 0xfffffff8U));
  }
  else
  {
    delta = (((u8 *) object2) - ((u8 *) object)) >> 3;
    item_ptr = object6;
    if (0 < delta)
    {
      offset = 0;
      object_ptr = object;
      do
      {
        word = object_ptr->u32_4;
        offset = offset + 1;
        item_ptr->u32_0 = object_ptr->u32_0;
        object_ptr = ((void *) object_ptr) + 8;
        item_ptr->u32_4 = word;
        item_ptr = (Arg5Object_cd63f9 *) (((u8 *) item_ptr) + 8);
      }
      while (offset != delta);
    }
    delta = (((u8 *) object3) - ((u8 *) object2)) >> 3;
    if (0 < delta)
    {
      offset = 0;
      do
      {
        word = object2->u32_4;
        offset = offset + 1;
        object->u32_0 = object2->u32_0;
        object2 = (Arg5Object_cd63f9 *) (((u8 *) object2) + 8);
        object->u32_4 = word;
        object = (Arg5Object_cd63f9 *) (((u8 *) object) + 8);
      }
      while (offset != delta);
    }
    delta = (((u8 *) item_ptr) - ((u8 *) object6)) >> 3;
    if (0 < delta)
    {
      offset = 0;
      object_ptr = (void *) object3;
      do
      {
        word = ((u32 *) item_ptr)[-1];
        object3 = (void *) (((u8 *) object_ptr) + (-8));
        offset = offset + 1;
        *object3 = ((u32 *) item_ptr)[-2];
        ((u32 *) object_ptr)[-1] = word;
        item_ptr = (Arg5Object_cd63f9 *) (((u8 *) item_ptr) + (-8));
        object_ptr = (void *) object3;
      }
      while (offset != delta);
    }
  }
  return object3;
}
