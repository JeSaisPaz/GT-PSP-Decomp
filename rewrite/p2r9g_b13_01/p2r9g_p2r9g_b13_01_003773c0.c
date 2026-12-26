/* GT PSP EBOOT 0x003773c0 - leaf helper */
#include "p2r9g_b13_01.h"
u32 p2r9g_p2r9g_b13_01_003773c0(Arg0Object_9bd53d *object, s32 value2, u32 value3, void *value4)
{
  u16 word;
  LocalView_p2r9g_b13_01_003773c0_tmp *object_ptr;
  void *aux_ptr;
  object_ptr = (void *) FUN_003756c4();
  if (object_ptr->s32_38 == 0)
  {
    aux_ptr = (void *) FUN_003756c4();
    FUN_00374430(aux_ptr);
  }
  if (2 < value3)
  {
    return 0xffffffff;
  }
  if (((s32) ((__UINTPTR_TYPE__) value4)) < 0)
  {
    return 0xffffffff;
  }
  FUN_73c9_0037407c(object);
  object->s32_4 = 0;
  object->s32_18 = 0;
  if ((object->u16_c & 0x80) == 0)
  {
    word = object->u16_c & 0xff7c;
    object->u16_c = word;
  }
  else
  {
    aux_ptr = (void *) FUN_003756c4();
    FUN_003314a4(aux_ptr, object->s32_10);
    object->s32_10 = 0;
    word = object->u16_c & 0xff7c;
    object->u16_c = word;
  }
  aux_ptr = 0;
  if (value3 == 2)
  {
    label_1:
    object->u16_c = word | 2;

    object->s32_14 = 1;
    object->s32_10 = ((s32) ((__INTPTR_TYPE__) object)) + 0x43;
    object->s32_8 = 0;
    object->s32_0 = ((s32) ((__INTPTR_TYPE__) object)) + 0x43;
    return (u32) ((__UINTPTR_TYPE__) aux_ptr);
  }
  if (value2 == 0)
  {
    if (value4 == 0)
    {
      value4 = (void *) ((__INTPTR_TYPE__) 0x400);
    }
    value2 = FUN_00331da0(value4);
    if (value2 == 0)
    {
      value2 = FUN_e041_00331da0(0x400);
      value4 = (void *) ((__INTPTR_TYPE__) 0x400);
      if (value2 == 0)
      {
        word = object->u16_c;
        aux_ptr = (void *) ((__INTPTR_TYPE__) 0xffffffff);
        goto label_1;
      }
    }
    word = object->u16_c | 0x80;
    object->u16_c = word;
  }
  if (value3 != 0)
  {
    if (value3 != 1)
      goto label_2;
    object_ptr = (LocalView_p2r9g_b13_01_003773c0_tmp *) ((__INTPTR_TYPE__) (-((s32) ((__INTPTR_TYPE__) value4))));
    if (value2 == 0)
    {
      object_ptr = 0;
    }
    object->u16_c = word | 1;
    GT_STORE_P(object->ptr_18 , (void *) ((void *) object_ptr));
  }
  object_ptr = (void *) FUN_003756c4();
  word = object->u16_c;
  GT_STORE_P(object_ptr->ptr_3c , (void *) gen_code_003745a4);
  object->s32_10 = value2;
  object->s32_0 = value2;
  GT_STORE_P(object->ptr_14 , (void *) value4);
  label_2:
  if ((word & 8) == 0)
  {
    return 0;
  }

  object_ptr = 0;
  if ((word & 3) == 0)
  {
    object_ptr = value4;
  }
  GT_STORE_P(object->ptr_8 , (void *) ((void *) object_ptr));
  return 0;
}
