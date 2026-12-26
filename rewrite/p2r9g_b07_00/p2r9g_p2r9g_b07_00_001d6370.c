/* GT PSP EBOOT 0x001d6370 - leaf helper */
#include "p2r9g_b07_00.h"
u32 p2r9g_p2r9g_b07_00_001d6370(Arg0Object_cfb4db *object, void *value2)
{
  LocalView_p2r9g_b07_00_001d6370_tmp *object_ptr;
  u32 word;
  FnPtr_001d6370_ptr value;
  value = (FnPtr_001d6370_ptr) ((__INTPTR_TYPE__) GT_LOAD_FN(FnPtr_001d6370_ptr, GT_LOAD_P(Vtable_001d6370_object, object->ptr_0)->ptr_1d0));
  if (((s8) object->u8_8c) != '\0')
  {
    object_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_001d6370_1, GT_LOAD_P(Vtable_001d6370_object, object->ptr_0)->ptr_1c8)(object));
    value2 = (void *) ((__INTPTR_TYPE__) ((((u8 *) object_ptr) - ((u8 *) value2)) + (-1)));
  }
  object_ptr = (void *) ((__INTPTR_TYPE__) (*value)(object, value2));
  word = object_ptr->u32_8;
  if (((s8) object->u8_8c) != '\0')
  {
    word = (u32) (object_ptr->u32_8 == 0);
  }
  return word;
}
