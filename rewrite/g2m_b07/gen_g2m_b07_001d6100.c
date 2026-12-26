/* GT PSP EBOOT 0x001d6100 - leaf helper */
#include "g2m_b07.h"
#include "../include/gt_fpu.h"
void gen_g2m_b07_001d6100(float value_f, Arg1Object_a578a0 *object2, s32 value3, u32 value4)
{
  (void) value4;
  u32 value = gt_fpu_bits(value_f);
  LocalView_g2m_b07_001d6100_tmp *object_ptr;
  FnPtr_001d6100_ptr word;
  if (((s8) object2->s32_8c) == '\0')
  {
    object_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_001d6100_1, GT_LOAD_P(Vtable_001d6100_object2, object2->ptr_0)->ptr_1d4)(object2, value3));
    object_ptr->u32_10 = value;
  }
  else
  {
    word = (FnPtr_001d6100_ptr) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_001d6100_1, GT_LOAD_P(Vtable_001d6100_object2, object2->ptr_0)->ptr_1d4));
    object_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_001d6100_2, GT_LOAD_P(Vtable_001d6100_object2, object2->ptr_0)->ptr_1c8)(object2));
    object_ptr = (void *) ((__INTPTR_TYPE__) (*word)(object2, (u8 *) ((__INTPTR_TYPE__) (((u32) (((s32) ((__INTPTR_TYPE__) ((void *) object_ptr))) - value3)) + (-1)))));
    object_ptr->u32_c = value;
  }
  GT_LOAD_FN(Vcall_001d6100_3, GT_LOAD_P(Vtable_001d6100_object2, object2->ptr_0)->ptr_198)(object2);
  return;
}
