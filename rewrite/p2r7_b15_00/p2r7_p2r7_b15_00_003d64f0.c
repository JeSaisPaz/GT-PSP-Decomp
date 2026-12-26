/* GT PSP EBOOT 0x003d64f0 - leaf helper */
#include "p2r7_b15_00.h"
s32 p2r7_p2r7_b15_00_003d64f0(Arg1Object_485b89 *object, Arg1Object_485b89 *object2)
{
  s32 state;
  void *aux_ptr;
  void *temp_ptr;
  u32 word;
  temp_ptr = GT_LOAD_P(void, object2->voidptr_0);
  word = object2->u32_4;
  while (1)
  {
    aux_ptr = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) object)[-2]);
    state = FUN_aae9_00331fd8(temp_ptr, aux_ptr);
    if ((-1) < state)
      break;
    GT_STORE_P(object->ptr_0 , aux_ptr);
    object->u32_4 = ((u32 *) object)[-1];
    object = ((void *) object) + (-8);
  }

  GT_STORE_P(object->ptr_0 , temp_ptr);
  object->u32_4 = word;
  return state;
}
