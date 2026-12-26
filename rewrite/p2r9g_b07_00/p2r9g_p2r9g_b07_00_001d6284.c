/* GT PSP EBOOT 0x001d6284 - leaf helper */
#include "p2r9g_b07_00.h"
u32 p2r9g_p2r9g_b07_00_001d6284(Arg0Object_5855ad *object, void *value2)
{
  LocalView_p2r9g_b07_00_001d6284_tmp *object_ptr;
  FnPtr_001d6284_ptr word;
  word = (FnPtr_001d6284_ptr) ((__INTPTR_TYPE__) GT_LOAD_FN(FnPtr_001d6284_ptr, GT_LOAD_P(Vtable_001d6284_object, object->ptr_0)->ptr_1d0));
  if (((s8) object->u8_8c) != '\0')
  {
    object_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_001d6284_1, GT_LOAD_P(Vtable_001d6284_object, object->ptr_0)->ptr_1c8)(object));
    value2 = (void *) ((__INTPTR_TYPE__) ((((u8 *) object_ptr) - ((u8 *) value2)) + (-1)));
  }
  object_ptr = (void *) ((__INTPTR_TYPE__) (*word)(object, value2));
  return object_ptr->u32_4;
}
