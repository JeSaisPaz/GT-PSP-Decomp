/* GT PSP EBOOT 0x001d6190 - leaf helper */
#include "g2m_b07.h"
#include "../include/gt_fpu.h"
u32 gen_g2m_b07_001d6190(float value_f, Arg1Object_7afa8d *object2, void *value3, u32 value4)
{
  (void) value4;
  u32 value = gt_fpu_bits(value_f);
  LocalView_g2m_b07_001d6190_tmp *object_ptr;
  FnPtr_001d6190_ptr word;
  word = (FnPtr_001d6190_ptr) ((__INTPTR_TYPE__) GT_LOAD_FN(FnPtr_001d6190_ptr, GT_LOAD_P(Vtable_001d6190_object2, object2->ptr_0)->ptr_1d4));
  if (((s8) object2->s32_8c) != '\0')
  {
    object_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_001d6190_1, GT_LOAD_P(Vtable_001d6190_object2, object2->ptr_0)->ptr_1c8)(object2));
    value3 = (void *) ((__INTPTR_TYPE__) ((((u8 *) object_ptr) - ((u8 *) value3)) + (-1)));
  }
  object_ptr = (void *) ((__INTPTR_TYPE__) (*word)(object2, value3));
  object_ptr->u32_14 = value;
  return GT_LOAD_FN(Vcall_001d6190_2, GT_LOAD_P(Vtable_001d6190_object2, object2->ptr_0)->ptr_198)(object2);
}
