/* GT PSP EBOOT 0x0033de58 - leaf helper */
#include "p2_b12_01.h"
u32 gen_p2_b12_01_0033de58(Arg0Object_ce3eff *value, s16 value2)
{
  s8 *aux_ptr;
  void *temp_ptr;
  LocalView_p2_b12_01_0033de58_ptr2 *object_ptr;
  s32 offset;
  LocalView_p2_b12_01_0033de58_ptr3 *item_ptr;
  u32 word;
  u8 *cursor;
  FUN_003304e0(((void *) value) + 0x12c);
  if (value->s32_8d4 == 0)
  {
    word = 1;
  }
  else
  {
    offset = 0;
    cursor = ((void *) value) + 0x454;
    if (value->u8_854 == '\0')
    {
      do
      {
        offset = offset + 1;
        if (value->s32_8d4 == offset)
        {
          word = 1;
          goto label_1;
        }
        aux_ptr = (void *) (cursor + 0x401);
        cursor = cursor + 1;
      }
      while ((*aux_ptr) == '\0');
      if (offset < 0)
      {
        word = 1;
        goto label_1;
      }
      offset = offset * 4;
    }
    else
    {
      offset = 0;
    }
    item_ptr = (void *) (GT_LOAD_P(u32, *((GT_PTR32(u32) *) (((u8 *) (((void *) value) + offset)) + 0x454))));
    word = 1;
    if (item_ptr == 0)
    {
      word = 1;
    }
    else
    {
      object_ptr = GT_LOAD_P(LocalView_p2_b12_01_0033de58_ptr2, item_ptr->ptr_0);
      while (1)
      {
        if (object_ptr == 0)
        {
          item_ptr = GT_LOAD_P(LocalView_p2_b12_01_0033de58_ptr3, item_ptr->ptr_8);
        }
        else
          if (object_ptr->s16_16 == value2)
        {
          if ((((s8) object_ptr->s16_8) == '\0') && ((temp_ptr = FUN_0033daf4(value, (s32) object_ptr->s16_0), temp_ptr == 0)))
          {
            word = 0;
          }
          item_ptr = GT_LOAD_P(LocalView_p2_b12_01_0033de58_ptr3, item_ptr->ptr_8);
        }
        else
        {
          item_ptr = GT_LOAD_P(LocalView_p2_b12_01_0033de58_ptr3, item_ptr->ptr_8);
        }
        if (item_ptr == 0)
          break;
        object_ptr = GT_LOAD_P(LocalView_p2_b12_01_0033de58_ptr2, item_ptr->ptr_0);
      }

    }
  }
  label_1:
  FUN_73c9_0033057c(((void *) value) + 0x12c);

  return word;
}
