/* GT PSP EBOOT 0x003d66d8 - leaf helper */
#include "p2_b15_00.h"
Arg0Object_485b89 *gen_p2_b15_00_003d66d8(Arg0Object_485b89 *object, Arg2Object_8b3fb7 *object2, Arg2Object_8b3fb7 *object3)
{
  s32 state;
  u32 word;
  u32 value;
  u32 *cursor;
  void *aux_ptr;
  void *temp_ptr;
  void *call_ptr;
  temp_ptr = GT_LOAD_P(void, object3->voidptr_0);
  while (1)
  {
    while (1)
    {
      call_ptr = GT_LOAD_P(void, object->voidptr_0);
      state = FUN_aae9_00331fd8(call_ptr, temp_ptr);
      if ((-1) < state)
        break;
      object = ((void *) object) + 8;
    }

    do
    {
      cursor = (void *) object2;
      object2 = (Arg2Object_8b3fb7 *) (((u8 *) cursor) + (-8));
      aux_ptr = GT_LOAD_P(void, object2->voidptr_0);
      state = FUN_aae9_00331fd8(temp_ptr, aux_ptr);
    }
    while (state < 0);
    if (((void *) object2) <= ((void *) object))
      break;
    word = cursor[-1];
    value = object->u32_4;
    GT_STORE_P(object->ptr_0 , aux_ptr);
    object->u32_4 = word;
    object = ((void *) object) + 8;
    cursor[-1] = value;
    GT_STORE_P(object2->ptr_0 , call_ptr);
  }

  return object;
}
