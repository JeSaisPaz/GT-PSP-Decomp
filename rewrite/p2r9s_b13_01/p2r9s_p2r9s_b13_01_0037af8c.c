/* GT PSP EBOOT 0x0037af8c - leaf helper */
#include "p2r9s_b13_01.h"
u32 p2r9s_p2r9s_b13_01_0037af8c(u32 value, Arg1Object_5e6a2f *object2)
{
  u16 word;
  LocalView_p2r9s_b13_01_0037af8c_tmp *object_ptr;
  void *aux_ptr;
  LocalView_p2r9s_b13_01_0037af8c_tmp3 *item_ptr;
  u32 data_word;
  u32 state;
  if (value == 0xffffffff)
  {
    return 0xffffffff;
  }
  object_ptr = (void *) FUN_003756c4();
  if (object_ptr->s32_38 == 0)
  {
    aux_ptr = (void *) FUN_003756c4();
    FUN_00374430(aux_ptr);
    word = (u16) object2->u32_c;
  }
  else
  {
    word = (u16) object2->u32_c;
  }
  object2->u16_c = word & 0xffdf;
  if ((word & 4) == 0)
  {
    if ((word & 0x10) == 0)
    {
      return 0xffffffff;
    }
    if ((word & 8) == 0)
    {
      object2->u16_c = (word & 0xffdf) | 4;
    }
    else
    {
      object_ptr = (void *) FUN_91c7_0037407c(object2);
      if (object_ptr != 0)
      {
        return 0xffffffff;
      }
      object2->u32_8 = 0;
      word = ((u16) object2->u32_c) & 0xfff7;
      object2->u16_c = word;
      object2->u32_18 = 0;
      object2->u16_c = word | 4;
    }
  }
  state = value & 0xff;
  if (object2->u32_30 != 0)
  {
    if (((s32) object2->u32_4) < ((s32) object2->u32_34))
    {
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b13_01_0037af8c_tmp3, object2->ptr_0);
    }
    else
    {
      object_ptr = (void *) FUN_0037ae5c(object2);
      if (object_ptr != 0)
      {
        return 0xffffffff;
      }
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b13_01_0037af8c_tmp3, object2->ptr_0);
    }
    GT_STORE_P(object2->ptr_0 , (void *) (((u8 *) item_ptr) - 1));
    ((s8 *) item_ptr)[-1] = (s8) value;
    object2->u32_4 = object2->u32_4 + 1;
    return state;
  }
  item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b13_01_0037af8c_tmp3, object2->ptr_0);
  if (object2->u32_10 != 0)
  {
    if (((void *) item_ptr) <= GT_LOAD_P(void, object2->voidptr_10))
    {
      data_word = object2->u32_4;
      goto label_1;
    }
    if (state == ((u8 *) item_ptr)[-1])
    {
      GT_STORE_P(object2->ptr_0 , (void *) (((u8 *) item_ptr) - 1));
      object2->u32_4 = object2->u32_4 + 1;
      return state;
    }
  }
  data_word = object2->u32_4;
  label_1:
  object2->u32_4 = 1;

  object2->u32_34 = 3;
  object2->u32_3c = data_word;
  GT_STORE_P(object2->ptr_38 , (void *) item_ptr);
  GT_STORE_P(object2->ptr_30 , (void *) (((void *) object2) + 0x40));
  GT_STORE_P(object2->ptr_0 , (LocalView_p2r9s_b13_01_0037af8c_tmp3 *) (((u8 *) object2) + 0x42));
  object2->s8_42 = (s8) value;
  return state;
}
