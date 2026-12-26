/* GT PSP EBOOT 0x003ad180 - leaf helper */
#include "p2r5_b14_01.h"
Arg0Object_570bc0 *p2r5_p2r5_b14_01_003ad180(Arg0Object_570bc0 *object, s32 *object2, s32 *object3)
{
  u8 *object2_bytes = (u8 *) object2;
  s32 state;
  s32 status;
  LocalView_p2r5_b14_01_003ad180_ptr *object_ptr;
  s32 offset;
  state = object2_bytes - ((u8 *) object);
  if (0 < (state >> 4))
  {
    status = *object3;
    if (object->s32_0 == status)
    {
      return object;
    }
    object_ptr = (void *) (&object->s32_4);
    if ((status == object->s32_4) || ((object_ptr = (void *) (&object->s32_8), status == object->s32_8)))
    {
      return (void *) object_ptr;
    }
    offset = 0;
    object_ptr = (void *) object;
    if (status == object->s32_c)
    {
      return (void *) (&object->s32_c);
    }
    while (object = (void *) (&object_ptr->s32_10), ((state >> 4) + (-1)) != offset)
    {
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
        return (void *) (&object_ptr->s32_18);
      }
      if (object_ptr->s32_1c == status)
      {
        return (void *) (((u8 *) object_ptr) + 28);
      }
      object_ptr = (void *) object;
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
