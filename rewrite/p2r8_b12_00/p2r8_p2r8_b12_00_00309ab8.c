/* GT PSP EBOOT 0x00309ab8 - leaf helper */
#include "p2r8_b12_00.h"
u32 p2r8_p2r8_b12_00_00309ab8(void)
{
  s32 state;
  u32 word;
  LocalView_p2r8_b12_00_00309ab8_ptr *object_ptr;
  LocalView_p2r8_b12_00_00309ab8_ptr2 *item_ptr;
  u32 value;
  if (GT_LOAD_P(void, gen_ptr_0057334c) == 0)
  {
    label_1:
    if (GT_LOAD_P(void, gen_ptr_0057334c) == 0)
    {
      label_2:
      value = 1;

      if (GT_LOAD_P(void, gen_ptr_0057334c) != 0)
      {
        object_ptr = (LocalView_p2r8_b12_00_00309ab8_ptr *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(void, gen_ptr_0057334c))[1]);
        item_ptr = GT_LOAD_P(void, gen_ptr_0057334c);
        while (1)
        {
          state = GT_LOAD_FN(Vcall_00309ab8_1, GT_LOAD_P(Vtable_00309ab8_ptr, object_ptr->ptr_0)->ptr_28)(object_ptr);
          value = 0;
          if (state == 0)
            break;
          item_ptr = GT_LOAD_P(LocalView_p2r8_b12_00_00309ab8_ptr2, item_ptr->ptr_0);
          if (item_ptr == 0)
          {
            value = 1;
            break;
          }
          object_ptr = GT_LOAD_P(LocalView_p2r8_b12_00_00309ab8_ptr, item_ptr->ptr_4);
        }

      }
    }
    else
    {
      object_ptr = (LocalView_p2r8_b12_00_00309ab8_ptr *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(void, gen_ptr_0057334c))[1]);
      item_ptr = GT_LOAD_P(void, gen_ptr_0057334c);
      while (1)
      {
        state = GT_LOAD_FN(Vcall_00309ab8_1, GT_LOAD_P(Vtable_00309ab8_ptr, object_ptr->ptr_0)->ptr_24)(object_ptr);
        value = 0;
        if (state == 0)
          break;
        item_ptr = GT_LOAD_P(LocalView_p2r8_b12_00_00309ab8_ptr2, item_ptr->ptr_0);
        if (item_ptr == 0)
          goto label_2;
        object_ptr = GT_LOAD_P(LocalView_p2r8_b12_00_00309ab8_ptr, item_ptr->ptr_4);
      }

    }

    word = value;
    if (GT_LOAD_P(void, gen_ptr_0057334c) != 0)
    {
      object_ptr = (LocalView_p2r8_b12_00_00309ab8_ptr *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(void, gen_ptr_0057334c))[1]);
      item_ptr = GT_LOAD_P(void, gen_ptr_0057334c);
      while (1)
      {
        state = GT_LOAD_FN(Vcall_00309ab8_1, GT_LOAD_P(Vtable_00309ab8_ptr, object_ptr->ptr_0)->ptr_2c)(object_ptr);
        word = 0;
        if (state == 0)
          break;
        item_ptr = GT_LOAD_P(LocalView_p2r8_b12_00_00309ab8_ptr2, item_ptr->ptr_0);
        if (item_ptr == 0)
        {
          return value;
        }
        object_ptr = GT_LOAD_P(LocalView_p2r8_b12_00_00309ab8_ptr, item_ptr->ptr_4);
      }

    }
  }
  else
  {
    object_ptr = (LocalView_p2r8_b12_00_00309ab8_ptr *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(void, gen_ptr_0057334c))[1]);
    item_ptr = GT_LOAD_P(void, gen_ptr_0057334c);
    while (state = GT_LOAD_FN(Vcall_00309ab8_1, GT_LOAD_P(Vtable_00309ab8_ptr, object_ptr->ptr_0)->ptr_1c)(object_ptr), state != 0)
    {
      item_ptr = GT_LOAD_P(LocalView_p2r8_b12_00_00309ab8_ptr2, item_ptr->ptr_0);
      if (item_ptr == 0)
        goto label_1;
      object_ptr = GT_LOAD_P(LocalView_p2r8_b12_00_00309ab8_ptr, item_ptr->ptr_4);
    }

    word = 0;
  }
  return word;
}
