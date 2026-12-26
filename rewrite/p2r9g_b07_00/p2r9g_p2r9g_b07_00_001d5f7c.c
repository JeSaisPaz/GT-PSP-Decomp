/* GT PSP EBOOT 0x001d5f7c - leaf helper */
#include "p2r9g_b07_00.h"
void p2r9g_p2r9g_b07_00_001d5f7c(Arg0Object_f77e75 *object, void *value2, u32 value3)
{
  LocalView_p2r9g_b07_00_001d5f7c_tmp *object_ptr;
  FnPtr_001d5f7c_ptr word;
  word = (FnPtr_001d5f7c_ptr) ((__INTPTR_TYPE__) GT_LOAD_FN(FnPtr_001d5f7c_ptr, GT_LOAD_P(Vtable_001d5f7c_object, object->ptr_0)->ptr_1d4));
  if (((s8) object->u8_8c) != '\0')
  {
    object_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_001d5f7c_1, GT_LOAD_P(Vtable_001d5f7c_object, object->ptr_0)->ptr_1c8)(object));
    value2 = (void *) ((__INTPTR_TYPE__) ((((u8 *) object_ptr) - ((u8 *) value2)) + (-1)));
    value3 = (u32) (value3 == 0);
  }
  object_ptr = (void *) ((__INTPTR_TYPE__) (*word)(object, value2));
  object_ptr->u32_8 = value3;
  return;
}
