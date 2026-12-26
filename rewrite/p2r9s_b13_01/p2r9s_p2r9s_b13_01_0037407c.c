/* GT PSP EBOOT 0x0037407c - leaf helper */
#include "p2r9s_b13_01.h"
void *p2r9s_p2r9s_b13_01_0037407c(Arg0Object_aaab58 *object)
{
  LocalView_p2r9s_b13_01_0037407c_tmp *object_ptr;
  s32 offset;
  u16 word;
  void *temp_ptr;
  void *call_ptr;
  if (object == 0)
  {
    temp_ptr = (void *) FUN_003754f4(GT_LOAD_P(void, gen_ptr_004dce60), gt_u32_from_ptr((const void *)gen_func_0037407c));
    return temp_ptr;
  }
  object_ptr = (void *) FUN_003756c4();
  if (object_ptr->s32_38 == 0)
  {
    temp_ptr = (void *) FUN_003756c4();
    FUN_00374430(temp_ptr);
    word = object->u16_c;
  }
  else
  {
    word = object->u16_c;
  }
  if ((word & 8) == 0)
  {
    temp_ptr = 0;
  }
  else
  {
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b13_01_0037407c_tmp, object->ptr_10);
    if (object_ptr == 0)
    {
      label_1:
      temp_ptr = 0;

    }
    else
    {
      call_ptr = (void *) GT_LOAD_P(void, object->voidptr_0);
      GT_STORE_P(object->ptr_0 , (void *) ((void *) object_ptr));
      call_ptr = (void *) ((__INTPTR_TYPE__) (((u8 *) call_ptr) - ((u8 *) object_ptr)));
      offset = 0;
      if ((word & 3) == 0)
      {
        offset = object->u32_14;
      }
      object->u32_8 = offset;
      do
      {
        if (((s32) ((__INTPTR_TYPE__) call_ptr)) < 1)
          goto label_1;
        offset = GT_LOAD_FN(Vcall_0037407c_1, object->ptr_24)(object->u32_1c, object_ptr, call_ptr);
        call_ptr = (void *) ((__INTPTR_TYPE__) (((u8 *) call_ptr) - offset));
        object_ptr = ((void *) object_ptr) + offset;
      }
      while (0 < offset);
      temp_ptr = (void *) ((__INTPTR_TYPE__) 0xffffffff);
      object->u16_c = object->u16_c | 0x40;
    }
  }
  return temp_ptr;
}
