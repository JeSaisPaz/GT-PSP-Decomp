/* GT PSP EBOOT 0x0037c324 - leaf helper */
#include "p2r8_b13_01.h"
u32 p2r8_p2r8_b13_01_0037c324(u8 value, Arg1Object_c7a70a *object2)
{
  u16 word;
  LocalView_p2r8_b13_01_0037c324_tmp *object_ptr;
  void *aux_ptr;
  u8 *temp_ptr;
  s32 state;
  u32 status;
  object_ptr = FUN_003756c4();
  if (object_ptr->s32_38 == 0)
  {
    aux_ptr = FUN_003756c4();
    FUN_00374430(aux_ptr);
    word = object2->u16_c;
  }
  else
  {
    word = object2->u16_c;
  }
  object2->s32_8 = object2->s32_18;
  if (((word & 8) == 0) || ((object_ptr = GT_LOAD_P(LocalView_p2r8_b13_01_0037c324_tmp, object2->ptr_10), object_ptr == 0)))
  {
    object_ptr = FUN_0037c4b0(object2);
    if (object_ptr != 0)
    {
      return 0xffffffff;
    }
    object_ptr = GT_LOAD_P(LocalView_p2r8_b13_01_0037c324_tmp, object2->ptr_10);
  }
  temp_ptr = GT_LOAD_P(void, object2->voidptr_0);
  status = (u32) value;
  state = ((s32) (temp_ptr - ((u8 *) object_ptr))) + 1;
  if (object2->s32_14 <= (temp_ptr - ((u8 *) object_ptr)))
  {
    object_ptr = FUN_0037407c(object2);
    state = 1;
    if (object_ptr != 0)
    {
      return 0xffffffff;
    }
    temp_ptr = GT_LOAD_P(void, object2->voidptr_0);
  }
  object2->s32_8 = object2->s32_8 + (-1);
  *temp_ptr = value;
  GT_STORE_P(object2->ptr_0 , (void *) (temp_ptr + 1));
  if (object2->s32_14 != state)
  {
    if ((object2->u16_c & 1) == 0)
    {
      return status;
    }
    if (status != 10)
    {
      return status;
    }
  }
  object_ptr = FUN_0037407c(object2);
  if (object_ptr == 0)
  {
    return status;
  }
  return 0xffffffff;
}
