/* GT PSP EBOOT 0x003ea09c - leaf helper */
#include "g2m_b15.h"
void *gen_g2m_b15_003ea09c(Arg0Object_a8f84a *value, Arg1Object_682b06 *object2, u32 value3)
{
  u32 result;
  s32 offset;
  s32 delta;
  void *aux_ptr;
  void *cursor;
  aux_ptr = (void *) GT_LOAD_P(void, value->voidptr_14);
  delta = ((s32) value->u32_18) >> 1;
  if ((value->u32_18 & 1) != 0)
  {
    aux_ptr = (void *) ((__INTPTR_TYPE__) GenPmfLookupPtr(GT_LOAD_P(void, *((GT_PTR32(void) *) (((u8 *) GT_LOAD_P(void, object2->voidptr_0)) + delta))), aux_ptr));
  }
  cursor = (void *) ((__INTPTR_TYPE__) ((FnPtr_003ea09c_ptr_0) aux_ptr)(object2->s32_0 + delta));
  offset = ((s32) value->u32_28) >> 1;
  if ((value->u32_28 & 1) == 0)
  {
    aux_ptr = (void *) GT_LOAD_P(void, value->voidptr_24);
  }
  else
  {
    aux_ptr = (void *) ((__INTPTR_TYPE__) GenPmfLookupPtr(GT_LOAD_P(void, *((GT_PTR32(void) *) (cursor + offset))), GT_LOAD_P(void, value->voidptr_24)));
  }
  result = FUN_00388590(value3);
  return ((FnPtr_003ea09c_ptr_1) aux_ptr)(cursor + offset, result);
}
