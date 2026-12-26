/* GT PSP EBOOT 0x00443338 - leaf helper */
#include "p3_v10_r8u_t07.h"
Arg0Object_570bc0 *p3v10_p3_v10_r8u_t07_00443338(Arg0Object_570bc0 *object, s32 *object2, s32 *object3)
{
  u8 *object2_bytes = (u8 *) object2;
  s32 *aux_ptr;
  s32 state;
  s32 status;
  LocalView_p3_v10_r8u_t07_00443338_ptr2 *object_ptr;
  s32 offset;
  s32 *temp_ptr;
  state = object2_bytes - ((u8 *) object);
  if (0 < (state >> 4))
  {
    status = *object3;
    if (status == object->s32_0)
    {
      return object;
    }
    if (object->s32_4 == status)
    {
      return (void *) (&object->s32_4);
    }
    if (object->s32_8 == status)
    {
      return (void *) (&object->s32_8);
    }
    offset = 0;
    object_ptr = (void *) object;
    if (object->s32_c == status)
    {
      return (void *) (&object->s32_c);
    }
    while (1)
    {
      temp_ptr = ((void *) object_ptr) + 0x1c;
      object = (void *) (&object_ptr->s32_10);
      if (((state >> 4) + (-1)) == offset)
        break;
      offset = offset + 1;
      if (object_ptr->s32_10 == status)
      {
        return object;
      }
      if (object_ptr->s32_14 == status)
      {
        return (void *) (&object_ptr->s32_14);
      }
      if (object_ptr->s32_18 == status)
      {
        return (void *) (((u8 *) object_ptr) + 24);
      }
      aux_ptr = (void *) (((u8 *) object_ptr) + 28);
      object_ptr = (void *) object;
      if (status == (*aux_ptr))
      {
        return (void *) temp_ptr;
      }
    }

    state = object2_bytes - ((u8 *) object);
  }
  state = state >> 2;
  if (state == 2)
  {
    state = *object3;
  }
  else
  {
    if (state != 3)
    {
      if (state != 1)
      {
        return (void *) object2;
      }
      state = *object3;
      goto label_1;
    }
    state = *object3;
    if (object->s32_0 == state)
    {
      return object;
    }
    object = (Arg0Object_570bc0 *) (((u8 *) object) + 4);
  }
  if (object->s32_0 == state)
  {
    return object;
  }
  object = (Arg0Object_570bc0 *) (((u8 *) object) + 4);
  label_1:
  if (object->s32_0 != state)
  {
    object = (void *) object2;
  }

  return object;
}
