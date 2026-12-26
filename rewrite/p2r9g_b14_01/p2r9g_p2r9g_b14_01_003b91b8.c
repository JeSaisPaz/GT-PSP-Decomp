/* GT PSP EBOOT 0x003b91b8 - leaf helper */
#include "p2r9g_b14_01.h"
u64 p2r9g_p2r9g_b14_01_003b91b8(Arg0Object_88cf4a *object, Arg1Object_fcfb62 *object2)
{
  s32 *aux_ptr;
  s32 state;
  LocalView_p2r9g_b14_01_003b91b8_tmp2 *object_ptr;
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b14_01_003b91b8_tmp2, object2->ptr_4);
  aux_ptr = (void *) (((u8 *) GT_LOAD_P(void, object2->voidptr_0)) + 4);
  if (object2->s32_0 == 0)
  {
    aux_ptr = 0;
  }
  state = *aux_ptr;
  object->s32_8 = object->s32_8 + (-1);
  if (object_ptr == 0)
  {
    object->s32_0 = state;
    if (state == 0)
    {
      object->s32_4 = 0;
    }
  }
  else
  {
    object_ptr->s32_4 = state;
    if (state == 0)
    {
      GT_STORE_P(object->ptr_4 , (void *) ((void *) object_ptr));
    }
  }
  return (((u64) ((__UINTPTR_TYPE__) object_ptr)) << 32) | ((u32) state);
}
