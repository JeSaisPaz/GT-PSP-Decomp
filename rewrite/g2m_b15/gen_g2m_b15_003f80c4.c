/* GT PSP EBOOT 0x003f80c4 - leaf helper */
#include "g2m_b15.h"
void gen_g2m_b15_003f80c4(Arg0Object_a8dcaf *value, u32 value2, Arg2Object_682b06 *object3, u32 value4, void *value5)
{
  s32 offset;
  s32 delta;
  void *aux_ptr;
  float result;
  float call_result;
  void *cursor;
  (void) value2;
  (void) value4;
  result = FUN_0029e898(value5);
  call_result = FUN_0029e898((void *) (((u8 *) value5) + 4));
  aux_ptr = (void *) GT_LOAD_P(void, value->voidptr_14);
  delta = ((s32) value->u32_18) >> 1;
  if ((value->u32_18 & 1) != 0)
  {
    aux_ptr = (void *) ((__INTPTR_TYPE__) GenPmfLookupPtr(GT_LOAD_P(void, *((GT_PTR32(void) *) (((u8 *) GT_LOAD_P(void, object3->voidptr_0)) + delta))), aux_ptr));
  }
  cursor = (void *) ((__INTPTR_TYPE__) ((FnPtr_003f80c4_ptr_0) aux_ptr)(object3->s32_0 + delta));
  offset = ((s32) value->u32_20) >> 1;
  if ((value->u32_20 & 1) == 0)
  {
    aux_ptr = (void *) GT_LOAD_P(void, value->voidptr_1c);
  }
  else
  {
    aux_ptr = (void *) ((__INTPTR_TYPE__) GenPmfLookupPtr(GT_LOAD_P(void, *((GT_PTR32(void) *) (cursor + offset))), GT_LOAD_P(void, value->voidptr_1c)));
  }
  ((FnPtr_003f80c4_ptr_1) aux_ptr)(cursor + offset, result, call_result);
  return;
}
