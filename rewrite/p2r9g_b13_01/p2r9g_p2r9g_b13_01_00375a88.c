/* GT PSP EBOOT 0x00375a88 - leaf helper */
#include "p2r9g_b13_01.h"
u32 *p2r9g_p2r9g_b13_01_00375a88(u32 *object, Arg1Object_67f36f *object2, u32 value3)
{
  u32 word;
  u32 *aux_ptr;
  u32 value;
  u32 data_word;
  LocalView_p2r9g_b13_01_00375a88_ptr2 *object_ptr;
  s32 offset;
  u32 delta;
  u32 distance;
  if (((((u32) ((__UINTPTR_TYPE__) object2)) | ((u32) ((__UINTPTR_TYPE__) object))) & 3) == 0)
  {
    object_ptr = (void *) object;
    if ((value3 >> 4) != 0)
    {
      delta = 0;
      do
      {
        value = object2->u32_8;
        data_word = object2->u32_c;
        word = object2->u32_0;
        delta = delta + 1;
        object_ptr->u32_4 = object2->u32_4;
        object2 = ((void *) object2) + 0x10;
        object_ptr->u32_0 = word;
        object_ptr->u32_8 = value;
        object_ptr->u32_c = data_word;
        object_ptr = ((void *) object_ptr) + 0x10;
      }
      while (delta != (value3 >> 4));
    }
    delta = (value3 & 0xf) >> 2;
    if (delta != 0)
    {
      distance = 0;
      do
      {
        word = object2->u32_0;
        distance = distance + 1;
        object2 = (void *) (&object2->u32_4);
        object_ptr->u32_0 = word;
        object_ptr = (void *) (&object_ptr->u32_4);
      }
      while (delta != distance);
    }
    if ((value3 & 3) != 0)
    {
      aux_ptr = (u32 *) (((u8 *) object_ptr) + (value3 & 3));
      do
      {
        object_ptr->u8_0 = object2->u8_0;
        object_ptr = (LocalView_p2r9g_b13_01_00375a88_ptr2 *) (((u8 *) object_ptr) + 1);
        object2 = (Arg1Object_67f36f *) (((u8 *) object2) + 1);
      }
      while (((void *) object_ptr) != aux_ptr);
    }
  }
  else
  {
    delta = value3 + 3;
    if ((-1) < ((s32) value3))
    {
      delta = value3;
    }
    object_ptr = (void *) object;
    if ((((s32) delta) >> 2) != 0)
    {
      offset = 0;
      do
      {
        offset = offset + 1;
        word = object2->u32_0;
        object2 = (void *) (&object2->u32_4);
        object_ptr->u32_0 = word;
        object_ptr = (void *) (&object_ptr->u32_4);
      }
      while ((((s32) delta) >> 2) != offset);
    }
    aux_ptr = (u32 *) (((u8 *) object_ptr) + GenSrem((s32) value3, 4));
    if (0 < GenSrem((s32) value3, 4))
    {
      do
      {
        object_ptr->u8_0 = object2->u8_0;
        object_ptr = (LocalView_p2r9g_b13_01_00375a88_ptr2 *) (((u8 *) object_ptr) + 1);
        object2 = (Arg1Object_67f36f *) (((u8 *) object2) + 1);
      }
      while (((void *) object_ptr) != aux_ptr);
      return object;
    }
  }
  return object;
}
