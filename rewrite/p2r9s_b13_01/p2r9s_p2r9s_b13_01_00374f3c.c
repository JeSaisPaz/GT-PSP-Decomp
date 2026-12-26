/* GT PSP EBOOT 0x00374f3c - leaf helper */
#include "p2r9s_b13_01.h"
s32 p2r9s_p2r9s_b13_01_00374f3c(u32 *object, Arg1Object_0b7853 *object2)
{
  u16 word;
  LocalView_p2r9s_b13_01_00374f3c_tmp *object_ptr;
  void *aux_ptr;
  object_ptr = (void *) FUN_003756c4();
  if (object_ptr->s32_38 == 0)
  {
    aux_ptr = (void *) FUN_003756c4();
    FUN_00374430(aux_ptr);
    object_ptr = (void *) GT_LOAD_FN(Vcall_00374f3c_1, object2->ptr_28);
  }
  else
  {
    object_ptr = (void *) GT_LOAD_FN(Vcall_00374f3c_1, object2->ptr_28);
  }
  if (object_ptr == 0)
  {
    object_ptr = (LocalView_p2r9s_b13_01_00374f3c_tmp *) ((__INTPTR_TYPE__) (-1));
    *object = 0x1d;
  }
  else
  {
    FUN_0037407c(object2);
    word = object2->u16_c;
    if ((word & 0x1000) == 0)
    {
      object_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00374f3c_1, object2->ptr_28)(object2->u32_1c, 0, 1));
      if (object_ptr == ((void *) ((__INTPTR_TYPE__) (-1))))
      {
        return -1;
      }
      word = object2->u16_c;
    }
    else
    {
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b13_01_00374f3c_tmp, object2->ptr_50);
    }
    if ((word & 4) == 0)
    {
      if (((word & 8) != 0) && (object2->u32_0 != 0))
      {
        return (s32) ((__INTPTR_TYPE__) (((void *) object_ptr) + ((s32) (object2->u32_0 - object2->u32_10))));
      }
    }
    else
    {
      object_ptr = (LocalView_p2r9s_b13_01_00374f3c_tmp *) ((__INTPTR_TYPE__) (((u8 *) object_ptr) - ((u8 *) GT_LOAD_P(LocalView_p2r9s_b13_01_00374f3c_tmp, object2->ptr_4))));
      if (object2->u32_30 != 0)
      {
        object_ptr = (LocalView_p2r9s_b13_01_00374f3c_tmp *) ((__INTPTR_TYPE__) (((u8 *) object_ptr) - ((u8 *) GT_LOAD_P(LocalView_p2r9s_b13_01_00374f3c_tmp, object2->ptr_3c))));
      }
    }
  }
  return (s32) ((__INTPTR_TYPE__) object_ptr);
}
