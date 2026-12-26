/* GT PSP EBOOT 0x00332018 - leaf helper */
#include "p2r9s_b12_00.h"
Arg0Object_05566f *p2r9s_p2r9s_b12_00_00332018(Arg0Object_05566f *object, u32 value2, u32 value3)
{
  s32 offset;
  u32 delta;
  LocalView_p2r9s_b12_00_00332018_ptr *object_ptr;
  u8 *aux_ptr;
  u8 word;
  u32 value;
  u8 *object_bytes = (u8 *) object;
  value = (value2 & 0xff) << 8;
  word = (u8) (value2 & 0xffff00ff);
  switch (value3)
  {
    case 0:
      break;

    case 8:
      object->u8_7 = word;

    case 7:
      object->u8_6 = word;

    case 6:
      object->u8_5 = word;

    case 5:
      object->u8_4 = word;

    case 4:
      object->u8_3 = word;

    case 3:
      object->u8_2 = word;

    case 2:
      object->u8_1 = word;

    case 1:
      object->u8_0 = word;
      break;

    default:
      value = ((value2 & 0xff) | value) | (((value2 & 0xffff00ff) | value) << 0x10);
      object_ptr = (void *) object;
      if ((((u32) ((__UINTPTR_TYPE__) object)) & 3) != 0)
    {
      delta = ((u32) ((__UINTPTR_TYPE__) object)) & 3;
      *((u32 *) (object_bytes - (s32) delta)) = ((*((u32 *) (object_bytes - (s32) delta))) & (((u32) (0xffffffffull >> ((4 - delta) * 8))))) | (value << (delta * 8));
      offset = (((u32) ((__UINTPTR_TYPE__) object)) & 3) - 4;
      object_ptr = (LocalView_p2r9s_b12_00_00332018_ptr *) (object_bytes - offset);
      value3 = value3 + offset;
    }
      if ((value3 >> 7) != 0)
    {
      offset = (((u32) ((__UINTPTR_TYPE__) object_ptr)) & 0x3f) - 0x40;
      if ((((u32) ((__UINTPTR_TYPE__) object_ptr)) & 0x3f) != 0)
      {
        value3 = value3 + offset;
        do
        {
          object_ptr->u32_0 = value;
          offset = offset + 4;
          object_ptr = (void *) (&object_ptr->u32_4);
        }
        while (offset != 0);
      }
      delta = value3 >> 6;
      if ((delta != 0) && ((value3 = value3 & 0x3f, (-1) < (((s32) ((__INTPTR_TYPE__) object_ptr)) << 5))))
      {
        do
        {
          GenCacheOp(0x18, object_ptr);
          delta = delta - 1;
          object_ptr->u32_0 = value;
          object_ptr->u32_4 = value;
          object_ptr->u32_8 = value;
          object_ptr->u32_c = value;
          object_ptr->u32_10 = value;
          object_ptr->u32_14 = value;
          object_ptr->u32_18 = value;
          object_ptr->u32_1c = value;
          object_ptr->u32_20 = value;
          object_ptr->u32_24 = value;
          object_ptr->u32_28 = value;
          object_ptr->u32_2c = value;
          object_ptr->u32_30 = value;
          object_ptr->u32_34 = value;
          object_ptr->u32_38 = value;
          object_ptr->u32_3c = value;
          object_ptr = ((void *) object_ptr) + 0x40;
        }
        while (delta != 0);
      }
    }
      for (delta = value3 >> 4; delta != 0; delta = delta - 1)
    {
      object_ptr->u32_0 = value;
      object_ptr->u32_4 = value;
      object_ptr->u32_8 = value;
      object_ptr->u32_c = value;
      object_ptr = (void *) (&object_ptr->u32_10);
    }

      switch (value3 & 0xc)
    {
      case 0xc:
        object_ptr->u32_8 = value;

      case 8:
        object_ptr->u32_4 = value;

      case 4:
        object_ptr->u32_0 = value;

    }

      if ((value3 & 3) != 0)
    {
      aux_ptr = (((u8 *) object_ptr) + (value3 & 3)) + (value3 & 0xc);
      delta = ((u32) ((__UINTPTR_TYPE__) aux_ptr)) & 3;
      object_ptr = (void *) (aux_ptr - (s32) delta);
      object_ptr->u32_0 = (object_ptr->u32_0 & (((u32) (0xffffffffull << ((delta + 1) * 8))))) | (value >> ((3 - delta) * 8));
      return object;
    }

  }

  return object;
}
/* gt-local-literal: compiler-generated switch jump table */
