/* GT PSP EBOOT 0x0037ae5c - leaf helper */
#include "p2_b13_01.h"
u32 gen_p2_b13_01_0037ae5c(Arg0Object_71b62b *object)
{
  void *aux_ptr;
  void *temp_ptr;
  u8 *call_ptr;
  LocalView_p2_b13_01_0037ae5c_ptr2 *object_ptr;
  s32 offset;
  if (GT_LOAD_P(void, object->voidptr_30) == (((void *) object) + 0x40))
  {
    aux_ptr = FUN_003756c4();
    temp_ptr = FUN_00331dac(aux_ptr, 0x400);
    if (temp_ptr != 0)
    {
      object->s32_34 = 0x400;
      GT_STORE_P(object->ptr_30 , temp_ptr);
      offset = 2;
      object_ptr = (void *) object;
      do
      {
        call_ptr = (((u8 *) temp_ptr) + 0x3fd) + offset;
        offset = offset + (-1);
        *call_ptr = object_ptr->u8_42;
        object_ptr = (LocalView_p2_b13_01_0037ae5c_ptr2 *) (((u8 *) object_ptr) + (-1));
      }
      while (offset != (-1));
      GT_STORE_P(object->ptr_0 , (void *) (((u8 *) temp_ptr) + 0x3fd));
      return 0;
    }
  }
  else
  {
    offset = object->s32_34;
    aux_ptr = FUN_003756c4();
    temp_ptr = FUN_00331eb8(aux_ptr, object->s32_30, offset << 1);
    if (temp_ptr != 0)
    {
      FUN_32b2_00375a88((void *) (((u8 *) temp_ptr) + offset), temp_ptr, offset);
      object->s32_34 = offset << 1;
      GT_STORE_P(object->ptr_0 , (void *) (((u8 *) temp_ptr) + offset));
      GT_STORE_P(object->ptr_30 , temp_ptr);
      return 0;
    }
  }
  return 0xffffffff;
}
