/* GT PSP EBOOT 0x001d6838 - leaf helper */
#include "p2r9g_b07_00.h"
float p2r9g_p2r9g_b07_00_001d6838(Arg0Object_6bee08 *object, void *value2)
{
  LocalView_p2r9g_b07_00_001d6838_tmp *object_ptr;
  FnPtr_001d6838_ptr word;
  word = (FnPtr_001d6838_ptr) ((__INTPTR_TYPE__) GT_LOAD_FN(FnPtr_001d6838_ptr, GT_LOAD_P(Vtable_001d6838_object, object->ptr_0)->ptr_1d0));
  if (((s8) object->u8_8c) != '\0')
  {
    object_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_001d6838_1, GT_LOAD_P(Vtable_001d6838_object, object->ptr_0)->ptr_1c8)(object));
    value2 = (void *) ((__INTPTR_TYPE__) ((((u8 *) object_ptr) - ((u8 *) value2)) + (-1)));
  }
  object_ptr = (void *) ((__INTPTR_TYPE__) (*word)(object, value2));
  return GenAddF(GenAddF(object_ptr->f32_c, object_ptr->f32_10), object_ptr->f32_14);
}
