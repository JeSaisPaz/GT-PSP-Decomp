/* GT PSP EBOOT 0x001d6210 - leaf helper */
#include "p2r9g_b07_00.h"
void p2r9g_p2r9g_b07_00_001d6210(float value_float, Arg1Object_c63cdb *object2, void *value3, u32 value4)
{
  (void) value4;
  u32 value = gt_fpu_bits(value_float);
  LocalView_p2r9g_b07_00_001d6210_tmp *object_ptr;
  FnPtr_001d6210_ptr word;
  word = (FnPtr_001d6210_ptr) ((__INTPTR_TYPE__) GT_LOAD_FN(FnPtr_001d6210_ptr, GT_LOAD_P(Vtable_001d6210_object2, object2->ptr_0)->ptr_1d4));
  if (((s8) object2->s32_8c) != '\0')
  {
    object_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_001d6210_1, GT_LOAD_P(Vtable_001d6210_object2, object2->ptr_0)->ptr_1c8)(object2));
    value3 = (void *) ((__INTPTR_TYPE__) ((((u8 *) object_ptr) - ((u8 *) value3)) + (-1)));
  }
  object_ptr = (void *) ((__INTPTR_TYPE__) (*word)(object2, value3));
  object_ptr->u32_18 = value;
  return;
}
