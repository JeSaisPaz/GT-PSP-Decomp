/* GT PSP EBOOT 0x00418a2c - leaf helper */
#include "p2_b16_00.h"
s32 gen_p2_b16_00_00418a2c(u32 value, Arg1Object_2c39a4 *object2, Arg2Object_a1e933 *object3, u32 value4)
{
  u32 state;
  s32 word;
  u32 data_word;
  s32 status;
  s32 offset;
  LocalView_p2_b16_00_00418a2c_ptr *object_ptr;
  (void) value;
  offset = 0;
  if (value4 < 5)
  {
    label_1:
    if (value4 != 4)
    {
      return -1;
    }

    if (((s8) gen_arru8_004dd29c[object3->s8_0]) == (-1))
    {
      return -1;
    }
    if (((s8) gen_arru8_004dd29c[object3->s8_1]) != (-1))
    {
      state = (((s32) ((s8) gen_arru8_004dd29c[object3->s8_0])) << 0x12) | (((s32) ((s8) gen_arru8_004dd29c[object3->s8_1])) << 0xc);
      if (object3->s8_2 == 0x3d)
      {
        word = offset + 1;
        status = 1;
        if (object3->s8_3 == '=')
        {
          label_2:
          object2->u8_0 = (s8) (state >> 0x10);

          if (status == 1)
          {
            return word;
          }
          object2->u8_1 = (s8) (state >> 8);
          if (status == 2)
          {
            return word;
          }
          object2->u8_2 = (s8) state;
          return word;
        }
      }
      else
      {
        status = 2;
        if (((s8) gen_arru8_004dd29c[object3->s8_2]) != (-1))
        {
          state = state | (((s32) ((s8) gen_arru8_004dd29c[object3->s8_2])) << 6);
          word = offset + 2;
          if (object3->s8_3 != 0x3d)
          {
            state = state | ((s32) ((s8) gen_arru8_004dd29c[object3->s8_3]));
            if (((u32) ((s32) ((s8) gen_arru8_004dd29c[object3->s8_3]))) == 0xffffffff)
            {
              return -1;
            }
            word = offset + 3;
            status = 3;
          }
          goto label_2;
        }
      }
    }
  }
  else
  {
    if (((s8) gen_arru8_004dd29c[object3->s8_0]) == (-1))
    {
      return -1;
    }
    if (((s8) gen_arru8_004dd29c[object3->s8_1]) == (-1))
    {
      return -1;
    }
    if (((s8) gen_arru8_004dd29c[object3->s8_2]) == (-1))
    {
      return -1;
    }
    data_word = ((((s32) ((s8) gen_arru8_004dd29c[object3->s8_0])) << 0x12) | (((s32) ((s8) gen_arru8_004dd29c[object3->s8_1])) << 0xc)) | (((s32) ((s8) gen_arru8_004dd29c[object3->s8_2])) << 6);
    state = (u32) ((s8) gen_arru8_004dd29c[object3->s8_3]);
    offset = 0;
    object_ptr = (void *) object3;
    if (state == 0xffffffff)
    {
      return -1;
    }
    do
    {
      data_word = data_word | state;
      value4 = value4 - 4;
      object2->u8_0 = (s8) (data_word >> 0x10);
      object2->u8_1 = (s8) (data_word >> 8);
      object3 = (void *) (&object_ptr->s8_4);
      offset = offset + 3;
      object2->u8_2 = (s8) data_word;
      object2 = ((void *) object2) + 3;
      if (value4 < 5)
        goto label_1;
    }
    while ((((((s8) gen_arru8_004dd29c[object_ptr->s8_4]) != (-1)) && (((s8) gen_arru8_004dd29c[object_ptr->s8_5]) != (-1))) && ((data_word = ((((s32) ((s8) gen_arru8_004dd29c[object_ptr->s8_6])) << 6) | (((s32) ((s8) gen_arru8_004dd29c[object_ptr->s8_4])) << 0x12)) | (((s32) ((s8) gen_arru8_004dd29c[object_ptr->s8_5])) << 0xc), ((s8) gen_arru8_004dd29c[object_ptr->s8_6]) != (-1)))) && ((state = (u32) ((s8) gen_arru8_004dd29c[object_ptr->s8_7]), object_ptr = (void *) object3, state != 0xffffffff)));
  }
  return -1;
}
