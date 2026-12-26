/* GT PSP EBOOT 0x0040007c - leaf helper */
#include "g2m_b16.h"
void gen_g2m_b16_0040007c(Arg0Object_a8dcaf *value, u32 value2, Arg2Object_682b06 *object3)
{
  s32 offset;
  s32 delta;
  void *aux_ptr;
  void *cursor;
  (void) value2;
  aux_ptr = (void *) GT_LOAD_P(void, value->voidptr_14);
  delta = ((s32) value->u32_18) >> 1;
  if ((value->u32_18 & 1) != 0)
  {
    aux_ptr = (void *) ((__INTPTR_TYPE__) GenPmfLookupPtr(GT_LOAD_P(void, *((GT_PTR32(void) *) (((u8 *) GT_LOAD_P(void, object3->voidptr_0)) + delta))), aux_ptr));
  }
  cursor = (void *) ((__INTPTR_TYPE__) ((FnPtr_0040007c_ptr_0) aux_ptr)(object3->s32_0 + delta));
  offset = ((s32) value->u32_20) >> 1;
  if ((value->u32_20 & 1) == 0)
  {
    aux_ptr = (void *) GT_LOAD_P(void, value->voidptr_1c);
  }
  else
  {
    aux_ptr = (void *) ((__INTPTR_TYPE__) GenPmfLookupPtr(GT_LOAD_P(void, *((GT_PTR32(void) *) (cursor + offset))), GT_LOAD_P(void, value->voidptr_1c)));
  }
  ((FnPtr_0040007c_ptr_1) aux_ptr)(cursor + offset);
  return;
}
