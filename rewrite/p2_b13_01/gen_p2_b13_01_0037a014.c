/* GT PSP EBOOT 0x0037a014 - leaf helper */
#include "p2_b13_01.h"
u64 gen_p2_b13_01_0037a014(u32 *object, s8 *object2, Arg2Object_c799d8 *object3, u32 value4)
{
  u8 word;
  u64 value;
  u32 offset;
  s32 delta;
  u8 data_word;
  s32 state;
  u32 status;
  s8 *aux_ptr;
  s32 distance;
  s32 mode;
  u32 flag;
  u32 stride;
  s32 index;
  LocalView_p2_b13_01_0037a014_ptr2 *object_ptr;
  u32 result;
  u32 call_result;
  s32 out_value;
  s64 kind;
  aux_ptr = object2;
  while (1)
  {
    index = (s32) (*aux_ptr);
    object_ptr = (LocalView_p2_b13_01_0037a014_ptr2 *) (((u8 *) aux_ptr) + 1);
    if ((gen_arru8_00492bd9[index] & 8) == 0)
      break;
    aux_ptr = (void *) object_ptr;
  }

  if (index == 0x2d)
  {
    index = (s32) object_ptr->s8_0;
    data_word = 1;
    object_ptr = (LocalView_p2_b13_01_0037a014_ptr2 *) (((u8 *) aux_ptr) + 2);
  }
  else
  {
    data_word = 0;
    if (index == 0x2b)
    {
      index = (s32) object_ptr->s8_0;
      object_ptr = (LocalView_p2_b13_01_0037a014_ptr2 *) (((u8 *) aux_ptr) + 2);
    }
  }
  if ((value4 == 0) || (value4 == 0x10))
  {
    if ((index == 0x30) && ((object_ptr->s8_0 == 'x') || (object_ptr->s8_0 == 'X')))
    {
      index = (s32) object_ptr->s8_1;
      value4 = 0x10;
      object_ptr = ((void *) object_ptr) + 2;
      out_value = 0;
      goto label_1;
    }
    if (value4 == 0)
    {
      value4 = 8;
      out_value = 0;
      if (index != 0x30)
      {
        value4 = 10;
      }
      goto label_1;
    }
  }
  out_value = ((s32) value4) >> 0x1f;
  label_1:
  result = 0;

  call_result = 0x80000000;
  if (!data_word)
  {
    result = 0xffffffff;
    call_result = 0x7fffffff;
  }
  state = FUN_0036c8c4(result, call_result, value4, out_value);
  kind = FUN_0036c2b4(result, call_result, value4, out_value);
  status = (u32) (((u64) kind) >> 0x20);
  flag = 0;
  stride = 0;
  mode = 0;
  do
  {
    word = gen_arru8_00492bd9[index];
    distance = index + (-0x30);
    if ((word & 4) == 0)
    {
      if ((word & 3) == 0)
      {
        label_2:
        if (mode < 0)
        {
          flag = 0;
          stride = 0x80000000;
          if (data_word)
          {
            *object = 0x22;
          }
          else
          {
            flag = 0xffffffff;
            stride = 0x7fffffff;
            *object = 0x22;
          }
        }
        else
          if (data_word)
        {
          flag = -flag;
          stride = (-((u32) (flag != 0))) - stride;
        }

        if (object3 != 0)
        {
          if (mode != 0)
          {
            object2 = ((void *) object_ptr) + (-1);
          }
          GT_STORE_P(object3->ptr_0 , object2);
        }
        return (((u64) stride) << 32) | ((u32) flag);
      }
      distance = 0x37;
      if ((word & 1) == 0)
      {
        distance = 0x57;
      }
      distance = index - distance;
    }
    if (((s32) value4) <= distance)
      goto label_2;
    if (((mode < 0) || (status < stride)) || ((status == stride) && (((u32) kind) < flag)))
    {
      label_3:
      mode = -1;

      index = (s32) object_ptr->s8_0;
      object_ptr = (void *) (&object_ptr->s8_1);
    }
    else
    {
      value = (u64) flag;
      offset = (u32) (value * value4);
      if ((kind == ((((u64) stride) << 32) | ((u32) flag))) && (state < distance))
        goto label_3;
      index = (s32) object_ptr->s8_0;
      mode = 1;
      object_ptr = (void *) (&object_ptr->s8_1);
      delta = flag * out_value;
      flag = offset + distance;
      stride = (((((u32) (flag < offset)) + ((s32) ((value * value4) >> 0x20))) + delta) + (value4 * stride)) + (distance >> 0x1f);
    }
  }
  while (1);
}
