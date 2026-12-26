/* GT PSP EBOOT 0x003d77d4 - leaf helper */
#include "p2_b15_00.h"
Arg0Object_b293d0 *gen_p2_b15_00_003d77d4(Arg0Object_b293d0 *object, u32 *object2, u32 value3, u32 value4)
{
  u8 word;
  u32 *cursor;
  LocalView_p2_b15_00_003d77d4_ptr2 *object_ptr;
  u32 state;
  u32 status;
  u32 mode;
  u32 flag;
  do
  {
    flag = object->u32_4;
    mode = object->u32_0;
    while ((((s32) flag) < ((s32) value4)) || ((flag == value4) && (mode < value3)))
    {
      flag = object->u32_c;
      mode = object->u32_8;
      object = (void *) (&object->u32_8);
    }

    object_ptr = (LocalView_p2_b15_00_003d77d4_ptr2 *) (((u8 *) object2) + (-8));
    status = object2[-1];
    state = object_ptr->u32_0;
    cursor = (void *) object_ptr;
    if ((((s32) value4) < ((s32) status)) || ((word = ((void *) object) < ((void *) object_ptr), (value4 == status) && ((word = ((void *) object) < ((void *) object_ptr), value3 < state)))))
    {
      do
      {
        do
        {
          object_ptr = (LocalView_p2_b15_00_003d77d4_ptr2 *) (((u8 *) cursor) + (-8));
          status = cursor[-1];
          state = object_ptr->u32_0;
          cursor = (void *) object_ptr;
        }
        while (((s32) value4) < ((s32) status));
        word = ((void *) object) < ((void *) object_ptr);
        if (value4 != status)
          goto label_1;
      }
      while (value3 < state);
      word = ((void *) object) < ((void *) object_ptr);
    }
    label_1:
    if (!word)
    {
      return object;
    }

    object->u32_0 = state;
    object->u32_4 = status;
    object = (void *) (&object->u32_8);
    object_ptr->u32_0 = mode;
    object_ptr->u32_4 = flag;
    object2 = (void *) object_ptr;
  }
  while (1);
}
