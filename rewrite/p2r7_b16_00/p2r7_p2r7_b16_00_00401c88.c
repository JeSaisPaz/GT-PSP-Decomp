/* GT PSP EBOOT 0x00401c88 - leaf helper */
#include "p2r7_b16_00.h"
void p2r7_p2r7_b16_00_00401c88(Arg0Object_a8dcaf *value, void *value2)
{
  void *cursor;
  s32 offset;
  void *aux_ptr;
  aux_ptr = GT_LOAD_P(void, value->voidptr_14);
  if ((value->u32_18 & 1) != 0)
  {
    aux_ptr = (void *) GenPmfLookupPtr(GT_LOAD_P(void, *((GT_PTR32(void) *) (value2 + (((s32) value->u32_18) >> 1)))), aux_ptr);
  }
  cursor = (void *) ((FnPtr_00401c88_ptr_0) aux_ptr)(0, gt_u32_from_ptr(value2));
  offset = ((s32) value->u32_20) >> 1;
  if ((value->u32_20 & 1) == 0)
  {
    aux_ptr = GT_LOAD_P(void, value->voidptr_1c);
  }
  else
  {
    aux_ptr = (void *) GenPmfLookupPtr(GT_LOAD_P(void, *((GT_PTR32(void) *) (cursor + offset))), GT_LOAD_P(void, value->voidptr_1c));
  }
  ((FnPtr_00401c88_ptr_1) aux_ptr)(cursor + offset);
  return;
}
