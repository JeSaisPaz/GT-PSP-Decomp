/* GT PSP EBOOT 0x00379d9c - leaf helper */
#include "p2r5_b13_01.h"
u32 p2r5_p2r5_b13_01_00379d9c(u32 *object, s8 *object2, Arg2Object_c799d8 *object3, u32 value4)
{
  s8 word;
  u8 value;
  u8 data_word;
  u32 field_value;
  s8 *aux_ptr;
  s32 offset;
  s32 index;
  LocalView_p2r5_b13_01_00379d9c_ptr2 *object_ptr;
  s32 state;
  u32 status;
  aux_ptr = object2;
  while (1)
  {
    index = (s32) (*aux_ptr);
    object_ptr = (LocalView_p2r5_b13_01_00379d9c_ptr2 *) (((u8 *) aux_ptr) + 1);
    if ((gen_arru8_00492bd9[index] & 8) == 0)
      break;
    aux_ptr = (void *) object_ptr;
  }

  if (index == 0x2d)
  {
    index = (s32) object_ptr->s8_0;
    data_word = 1;
    object_ptr = (LocalView_p2r5_b13_01_00379d9c_ptr2 *) (((u8 *) aux_ptr) + 2);
  }
  else
  {
    data_word = 0;
    if (index == 0x2b)
    {
      index = (s32) object_ptr->s8_0;
      object_ptr = (LocalView_p2r5_b13_01_00379d9c_ptr2 *) (((u8 *) aux_ptr) + 2);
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
  field_value = 0x80000000;
  if (!data_word)
  {
    field_value = 0x7fffffff;
  }
  if (value4 == 0)
  {
    GenTrap();
  }
  status = 0;
  state = 0;
  do
  {
    value = gen_arru8_00492bd9[index];
    offset = index + (-0x30);
    if ((value & 4) == 0)
    {
      if ((value & 3) == 0)
      {
        label_1:
        if (state < 0)
        {
          status = 0x80000000;
          if (data_word)
          {
            *object = 0x22;
          }
          else
          {
            status = 0x7fffffff;
            *object = 0x22;
          }
        }
        else
          if (data_word)
        {
          status = -status;
        }

        if (object3 != 0)
        {
          if (state != 0)
          {
            object2 = ((void *) object_ptr) + (-1);
          }
          GT_STORE_P(object3->ptr_0 , object2);
        }
        return status;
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
    if (state < 0)
    {
      label_2:
      word = object_ptr->s8_0;

      label_3:
      index = (s32) word;

      state = -1;
      object_ptr = (void *) (&object_ptr->s8_1);
    }
    else
    {
      if ((field_value / value4) < status)
      {
        word = object_ptr->s8_0;
        goto label_3;
      }
      if (((field_value / value4) == status) && (((s32) (field_value % value4)) < offset))
        goto label_2;
      status = offset + (status * value4);
      index = (s32) object_ptr->s8_0;
      state = 1;
      object_ptr = (void *) (&object_ptr->s8_1);
    }
  }
  while (1);
}
