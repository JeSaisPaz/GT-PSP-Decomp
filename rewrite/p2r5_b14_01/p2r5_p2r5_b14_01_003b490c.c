/* GT PSP EBOOT 0x003b490c - leaf helper */
#include "p2r5_b14_01.h"
Arg0Object_832bb8 *p2r5_p2r5_b14_01_003b490c(Arg0Object_832bb8 *object, s16 *object2, s32 *object3)
{
  u8 *object2_bytes = (u8 *) object2;
  s32 state;
  s32 status;
  LocalView_p2r5_b14_01_003b490c_ptr *object_ptr;
  s32 offset;
  state = object2_bytes - ((u8 *) object);
  if (0 < (state >> 3))
  {
    status = *object3;
    if (object->s16_0 == status)
    {
      return object;
    }
    object_ptr = (void *) (&object->s16_2);
    if ((status == object->s16_2) || ((object_ptr = (void *) (&object->s16_4), status == object->s16_4)))
    {
      return (void *) object_ptr;
    }
    offset = 0;
    object_ptr = (void *) object;
    if (status == object->s16_6)
    {
      return (void *) (&object->s16_6);
    }
    while (object = (void *) (&object_ptr->s16_8), ((state >> 3) + (-1)) != offset)
    {
      offset = offset + 1;
      if (object_ptr->s16_8 == status)
      {
        return object;
      }
      if (object_ptr->s16_a == status)
      {
        return (void *) (&object_ptr->s16_a);
      }
      if (object_ptr->s16_c == status)
      {
        return (void *) (&object_ptr->s16_c);
      }
      if (object_ptr->s16_e == status)
      {
        return (void *) (((u8 *) object_ptr) + 14);
      }
      object_ptr = (void *) object;
    }

    state = object2_bytes - ((u8 *) object);
  }
  state = state >> 1;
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
    if (object->s16_0 == state)
    {
      return object;
    }
    object = (Arg0Object_832bb8 *) (((u8 *) object) + 2);
  }
  if (object->s16_0 == state)
  {
    return object;
  }
  object = (Arg0Object_832bb8 *) (((u8 *) object) + 2);
  label_1:
  if (object->s16_0 != state)
  {
    object = (void *) object2;
  }

  return object;
}
