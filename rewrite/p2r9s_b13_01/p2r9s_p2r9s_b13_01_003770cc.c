/* GT PSP EBOOT 0x003770cc - leaf helper */
#include "p2r9s_b13_01.h"
u32 p2r9s_p2r9s_b13_01_003770cc(Arg0Object_ae0eb5 *object)
{
  u16 word;
  LocalView_p2r9s_b13_01_003770cc_tmp *object_ptr;
  void *aux_ptr;
  object_ptr = (void *) FUN_003756c4();
  if (object_ptr->s32_38 == 0)
  {
    aux_ptr = (void *) FUN_003756c4();
    FUN_00374430(aux_ptr);
    word = object->u16_c;
  }
  else
  {
    word = object->u16_c;
  }
  object->u32_4 = 0;
  if ((word & 0x20) != 0)
  {
    return 0xffffffff;
  }
  if ((word & 4) == 0)
  {
    if ((word & 0x10) == 0)
    {
      return 0xffffffff;
    }
    if ((word & 8) == 0)
    {
      object->u16_c = word | 4;
    }
    else
    {
      object_ptr = (void *) FUN_91c7_0037407c(object);
      if (object_ptr != 0)
      {
        return 0xffffffff;
      }
      word = object->u16_c;
      object->u32_8 = 0;
      object->u16_c = word & 0xfff7;
      object->u32_18 = 0;
      object->u16_c = (word & 0xfff7) | 4;
    }
  }
  else
    if (GT_LOAD_P(void, object->voidptr_30) != 0)
  {
    if (GT_LOAD_P(void, object->voidptr_30) == (((void *) object) + 0x40))
    {
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b13_01_003770cc_tmp, object->ptr_3c);
    }
    else
    {
      aux_ptr = (void *) FUN_003756c4();
      FUN_003314a4(aux_ptr, object->u32_30);
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b13_01_003770cc_tmp, object->ptr_3c);
    }
    object->u32_30 = 0;
    GT_STORE_P(object->ptr_4 , (void *) ((void *) object_ptr));
    if (object_ptr != 0)
    {
      object->u32_0 = object->u32_38;
      return 0;
    }
  }
  if (object->u32_10 == 0)
  {
    FUN_003757f0(object);
    word = object->u16_c;
  }
  else
  {
    word = object->u16_c;
  }
  if ((word & 3) == 0)
  {
    aux_ptr = (void *) GT_LOAD_P(void, object->voidptr_10);
  }
  else
  {
    FUN_10fb_003754f4(GT_LOAD_P(void, gen_ptr_004dce60), gen_code_003770a8);
    aux_ptr = (void *) GT_LOAD_P(void, object->voidptr_10);
  }
  GT_STORE_P(object->ptr_0 , (void *) aux_ptr);
  object_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_003770cc_1, object->ptr_20)(object->u32_1c, aux_ptr, object->u32_14));
  GT_STORE_P(object->ptr_4 , (void *) ((void *) object_ptr));
  aux_ptr = 0;
  word = object->u16_c & 0xdfff;
  object->u16_c = word;
  if (((u32) ((__UINTPTR_TYPE__) object_ptr)) < 1)
  {
    if (object_ptr == 0)
    {
      aux_ptr = (void *) ((__INTPTR_TYPE__) 0xffffffff);
      object->u16_c = word | 0x20;
    }
    else
    {
      aux_ptr = (void *) ((__INTPTR_TYPE__) 0xffffffff);
      object->u16_c = word | 0x40;
      object->u32_4 = 0;
    }
  }
  return (u32) ((__UINTPTR_TYPE__) aux_ptr);
}
