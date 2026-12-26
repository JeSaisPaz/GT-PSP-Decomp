/* GT PSP EBOOT 0x0037a314 - leaf helper */
#include "p2r5_b13_01.h"
u32 p2r5_p2r5_b13_01_0037a314(u32 *object, s8 *object2, Arg2Object_c799d8 *object3, u32 value4)
{
  s8 word;
  u8 value;
  u8 data_word;
  s8 *aux_ptr;
  s32 offset;
  s32 index;
  LocalView_p2r5_b13_01_0037a314_ptr2 *object_ptr;
  u32 state;
  s32 status;
  aux_ptr = object2;
  while (1)
  {
    index = (s32) (*aux_ptr);
    object_ptr = (LocalView_p2r5_b13_01_0037a314_ptr2 *) (((u8 *) aux_ptr) + 1);
    if ((gen_arru8_00492bd9[index] & 8) == 0)
      break;
    aux_ptr = (void *) object_ptr;
  }

  if (index == 0x2d)
  {
    index = (s32) object_ptr->s8_0;
    data_word = 1;
    object_ptr = (LocalView_p2r5_b13_01_0037a314_ptr2 *) (((u8 *) aux_ptr) + 2);
  }
  else
  {
    data_word = 0;
    if (index == 0x2b)
    {
      index = (s32) object_ptr->s8_0;
      object_ptr = (LocalView_p2r5_b13_01_0037a314_ptr2 *) (((u8 *) aux_ptr) + 2);
    }
  }
  if ((value4 == 0) || (value4 == 0x10))
  {
    if ((index == 0x30) && ((object_ptr->s8_0 == 'x') || (object_ptr->s8_0 == 'X')))
    {
      index = (s32) object_ptr->s8_1;
      object_ptr = ((void *) object_ptr) + 2;
      value4 = 0x10;
    }
    else
      if ((value4 == 0) && ((value4 = 8, index != 0x30)))
    {
      value4 = 10;
    }
  }
  if (value4 == 0)
  {
    GenTrap();
  }
  state = 0;
  status = 0;
  do
  {
    value = gen_arru8_00492bd9[index];
    offset = index + (-0x30);
    if ((value & 4) == 0)
    {
      if ((value & 3) == 0)
      {
        label_1:
        if (status < 0)
        {
          *object = 0x22;
          state = 0xffffffff;
        }
        else
          if (data_word)
        {
          state = -state;
        }

        if (object3 != 0)
        {
          if (status != 0)
          {
            object2 = ((void *) object_ptr) + (-1);
          }
          GT_STORE_P(object3->ptr_0 , object2);
        }
        return state;
      }
      offset = 0x37;
      if ((value & 1) == 0)
      {
        offset = 0x57;
      }
      offset = index - offset;
    }
    if (((s32) value4) <= offset)
      goto label_1;
    if (status < 0)
    {
      label_2:
      word = object_ptr->s8_0;

      label_3:
      index = (s32) word;

      status = -1;
      object_ptr = (void *) (&object_ptr->s8_1);
    }
    else
    {
      if ((0xffffffff / value4) < state)
      {
        word = object_ptr->s8_0;
        goto label_3;
      }
      if (((0xffffffff / value4) == state) && (((s32) (0xffffffffU % value4)) < offset))
        goto label_2;
      state = offset + (state * value4);
      index = (s32) object_ptr->s8_0;
      status = 1;
      object_ptr = (void *) (&object_ptr->s8_1);
    }
  }
  while (1);
}
