/* GT PSP EBOOT 0x0034dd60 - leaf helper */
#include "p2r8_b13_00.h"
u32 p2r8_p2r8_b13_00_0034dd60(Arg0Object_579a89 *value)
{
  u8 word;
  LocalView_p2r8_b13_00_0034dd60_tmp *object_ptr;
  s8 state;
  LocalView_p2r8_b13_00_0034dd60_tmp2 *item_ptr;
  s32 offset;
  s32 delta;
  s32 distance;
  s32 status;
  if (value->s32_14 != 1)
  {
    return 1;
  }
  item_ptr = GT_LOAD_P(LocalView_p2r8_b13_00_0034dd60_tmp2, value->ptr_c20);
  delta = 0;
  distance = 0;
  word = 1;
  do
  {
    while (1)
    {
      do
      {
        object_ptr = FUN_0034df38(item_ptr);
        if (object_ptr == 0)
        {
          return 0;
        }
        item_ptr = GT_LOAD_P(LocalView_p2r8_b13_00_0034dd60_tmp2, value->ptr_c20);
        state = '\0';
        offset = item_ptr->s32_20 + (-1);
        if (word)
        {
          delta = offset;
        }
        if (object_ptr->s8_c != '\0')
        {
          state = object_ptr->s8_4;
        }
        word = 0;
      }
      while (state != '<');
      if ((0 < distance) && (delta != offset))
      {
        if (GT_LOAD_FN(Vcall_0034dd60_1, value->ptr_c) != 0)
        {
          GT_LOAD_FN(Vcall_0034dd60_1, value->ptr_c)(value->u32_10, delta, offset - delta);
          item_ptr = GT_LOAD_P(LocalView_p2r8_b13_00_0034dd60_tmp2, value->ptr_c20);
        }
      }
      item_ptr = FUN_0034df38(item_ptr);
      if (item_ptr == 0)
      {
        return 2;
      }
      state = '\0';
      if (item_ptr->s8_c != '\0')
      {
        state = item_ptr->s8_4;
      }
      if (state != '!')
        break;
      status = fn_str_hbinaryreader_0034d774(value);
      if (status == 0)
      {
        return 4;
      }
      item_ptr = GT_LOAD_P(LocalView_p2r8_b13_00_0034dd60_tmp2, value->ptr_c20);
      label_1:
      word = 1;

    }

    if (state == '?')
    {
      status = FUN_0034d754(value);
      if (status == 0)
      {
        return 3;
      }
      item_ptr = GT_LOAD_P(LocalView_p2r8_b13_00_0034dd60_tmp2, value->ptr_c20);
      goto label_1;
    }
    status = FUN_0034dbf8(value);
    if (status == 1)
    {
      distance = distance + 1;
    }
    else
      if (status == 2)
    {
      distance = distance + (-1);
    }
    else
      if (status == 0)
    {
      return 5;
    }
    FUN_0034d8f4(value);
    item_ptr = GT_LOAD_P(LocalView_p2r8_b13_00_0034dd60_tmp2, value->ptr_c20);
    word = 1;
  }
  while (1);
}
