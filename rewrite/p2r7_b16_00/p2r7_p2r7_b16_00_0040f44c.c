/* GT PSP EBOOT 0x0040f44c - leaf helper */
#include "p2r7_b16_00.h"
void *p2r7_p2r7_b16_00_0040f44c(Arg0Object_a8f84a *value, Arg1Object_682b06 *object2, void *value3)
{
  s32 offset;
  s32 delta;
  void *aux_ptr;
  float result;
  void *cursor;
  aux_ptr = GT_LOAD_P(void, value->voidptr_14);
  delta = ((s32) value->u32_18) >> 1;
  if ((value->u32_18 & 1) != 0)
  {
    aux_ptr = (void *) GenPmfLookupPtr(GT_LOAD_P(void, *((GT_PTR32(void) *) (((u8 *) GT_LOAD_P(void, object2->voidptr_0)) + delta))), aux_ptr);
  }
  cursor = (void *) ((FnPtr_0040f44c_ptr_0) aux_ptr)(object2->s32_0 + delta);
  offset = ((s32) value->u32_28) >> 1;
  if ((value->u32_28 & 1) == 0)
  {
    aux_ptr = GT_LOAD_P(void, value->voidptr_24);
  }
  else
  {
    aux_ptr = (void *) GenPmfLookupPtr(GT_LOAD_P(void, *((GT_PTR32(void) *) (cursor + offset))), GT_LOAD_P(void, value->voidptr_24));
  }
  result = thunk_FUN_0029e898(value3);
  return ((FnPtr_0040f44c_ptr_1) aux_ptr)(cursor + offset, result);
}
