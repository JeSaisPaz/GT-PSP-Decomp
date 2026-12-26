/* GT PSP EBOOT 0x001d64e0 - leaf helper */
#include "p2r9g_b07_00.h"
float p2r9g_p2r9g_b07_00_001d64e0(Arg0Object_cbeb33 *object, s32 value2, u32 value3)
{
  LocalView_p2r9g_b07_00_001d64e0_tmp *object_ptr;
  FnPtr_001d64e0_ptr word;
  float value_f;
  if (((s8) object->u8_8c) == '\0')
  {
    object_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_001d64e0_1, GT_LOAD_P(Vtable_001d64e0_object, object->ptr_0)->ptr_1d0)(object, value2, value3));
    value_f = GenBitsF32((u32) object_ptr->u32_10);
  }
  else
  {
    word = (FnPtr_001d64e0_ptr) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_001d64e0_1, GT_LOAD_P(Vtable_001d64e0_object, object->ptr_0)->ptr_1d0));
    object_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_001d64e0_2, GT_LOAD_P(Vtable_001d64e0_object, object->ptr_0)->ptr_1c8)(object, value2, value3));
    object_ptr = (void *) ((__INTPTR_TYPE__) (*word)(object, (s32) ((u32) ((__INTPTR_TYPE__) object_ptr) - (u32) value2 - 1u), value3));
    value_f = GenBitsF32((u32) object_ptr->u32_c);
  }
  return value_f;
}
