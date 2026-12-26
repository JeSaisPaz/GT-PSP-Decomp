/* GT PSP EBOOT 0x0037c4b0 - leaf helper */
#include "p2_b13_01.h"
u32 gen_p2_b13_01_0037c4b0(Arg0Object_2c3817 *object)
{
  LocalView_p2_b13_01_0037c4b0_tmp *object_ptr;
  void *aux_ptr;
  u16 word;
  object_ptr = FUN_003756c4();
  if (object_ptr->s32_38 == 0)
  {
    aux_ptr = FUN_003756c4();
    FUN_00374430(aux_ptr);
    word = object->u16_c;
  }
  else
  {
    word = object->u16_c;
  }
  if ((word & 8) == 0)
  {
    if ((word & 0x10) == 0)
    {
      return 0xffffffff;
    }
    if ((word & 4) == 0)
    {
      object_ptr = GT_LOAD_P(LocalView_p2_b13_01_0037c4b0_tmp, object->ptr_10);
      word = word | 8;
      object->u16_c = word;
    }
    else
    {
      if (GT_LOAD_P(void, object->voidptr_30) != 0)
      {
        if (GT_LOAD_P(void, object->voidptr_30) == (((void *) object) + 0x40))
        {
          object->s32_30 = 0;
        }
        else
        {
          aux_ptr = FUN_003756c4();
          FUN_003314a4(aux_ptr, object->s32_30);
          word = object->u16_c;
          object->s32_30 = 0;
        }
      }
      object_ptr = GT_LOAD_P(LocalView_p2_b13_01_0037c4b0_tmp, object->ptr_10);
      object->u16_c = word & 0xffdb;
      word = (word & 0xffdb) | 8;
      object->s32_4 = 0;
      GT_STORE_P(object->ptr_0 , object_ptr);
      object->u16_c = word;
    }
  }
  else
  {
    object_ptr = GT_LOAD_P(LocalView_p2_b13_01_0037c4b0_tmp, object->ptr_10);
  }
  if (object_ptr == 0)
  {
    FUN_003757f0(object);
    word = object->u16_c;
  }
  if ((word & 1) != 0)
  {
    object->s32_8 = 0;
    object->s32_18 = -object->s32_14;
    return 0;
  }
  object_ptr = 0;
  if ((word & 2) == 0)
  {
    object_ptr = GT_LOAD_P(void, object->voidptr_14);
  }
  GT_STORE_P(object->ptr_8 , (void *) object_ptr);
  return 0;
}
