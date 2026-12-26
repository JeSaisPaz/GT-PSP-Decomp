/* GT PSP EBOOT 0x001d6070 - leaf helper */
#include "p2r9g_b07_00.h"
void p2r9g_p2r9g_b07_00_001d6070(Arg1Object_560c9e *object2, s32 value3, float fvalue, u32 value4)
{
  (void) value4;
  LocalView_p2r9g_b07_00_001d6070_tmp *object_ptr;
  FnPtr_001d6070_ptr word;
  if (((s8) object2->s32_8c) == '\0')
  {
    object_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_001d6070_1, GT_LOAD_P(Vtable_001d6070_object2, object2->ptr_0)->ptr_1d4)(object2, (void *) ((__INTPTR_TYPE__) value3)));
    object_ptr->u32_c = gt_fpu_bits(fvalue);
  }
  else
  {
    word = (FnPtr_001d6070_ptr) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_001d6070_1, GT_LOAD_P(Vtable_001d6070_object2, object2->ptr_0)->ptr_1d4));
    object_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_001d6070_2, GT_LOAD_P(Vtable_001d6070_object2, object2->ptr_0)->ptr_1c8)(object2));
    object_ptr = (void *) ((__INTPTR_TYPE__) (*word)(object2, (u8 *) ((__INTPTR_TYPE__) (((u32) (((s32) ((__INTPTR_TYPE__) ((void *) object_ptr))) - value3)) + (-1)))));
    object_ptr->u32_10 = gt_fpu_bits(fvalue);
  }
  GT_LOAD_FN(Vcall_001d6070_3, GT_LOAD_P(Vtable_001d6070_object2, object2->ptr_0)->ptr_198)(object2);
  return;
}
