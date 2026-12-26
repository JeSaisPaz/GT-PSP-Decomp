/* GT PSP EBOOT 0x001d6468 - leaf helper */
#include "p2r9g_b07_00.h"
float p2r9g_p2r9g_b07_00_001d6468(Arg0Object_3f2364 *object, s32 value2, u32 value3)
{
  (void) value3;
  LocalView_p2r9g_b07_00_001d6468_tmp *object_ptr;
  FnPtr_001d6468_ptr word;
  float value_f;
  if (((s8) object->u8_8c) == '\0')
  {
    object_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_001d6468_1, GT_LOAD_P(Vtable_001d6468_object, object->ptr_0)->ptr_1d0)(object, (void *) ((__INTPTR_TYPE__) value2)));
    value_f = GenBitsF32((u32) object_ptr->u32_c);
  }
  else
  {
    word = (FnPtr_001d6468_ptr) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_001d6468_1, GT_LOAD_P(Vtable_001d6468_object, object->ptr_0)->ptr_1d0));
    object_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_001d6468_2, GT_LOAD_P(Vtable_001d6468_object, object->ptr_0)->ptr_1c8)(object));
    object_ptr = (void *) ((__INTPTR_TYPE__) (*word)(object, (u8 *) ((__INTPTR_TYPE__) (((u32) (((s32) ((__INTPTR_TYPE__) ((void *) object_ptr))) - value2)) + (-1)))));
    value_f = GenBitsF32((u32) object_ptr->u32_10);
  }
  return value_f;
}
