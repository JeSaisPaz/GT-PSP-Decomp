/* GT PSP EBOOT 0x004024c8 - leaf helper */
#include "p2r7_b16_00.h"
void p2r7_p2r7_b16_00_004024c8(Arg0Object_a8f84a *value, void *value2, u32 value3)
{
  void *cursor;
  s32 offset;
  void *aux_ptr;
  aux_ptr = GT_LOAD_P(void, value->voidptr_14);
  if ((value->u32_18 & 1) != 0)
  {
    aux_ptr = (void *) GenPmfLookupPtr(GT_LOAD_P(void, *((GT_PTR32(void) *) (value2 + (((s32) value->u32_18) >> 1)))), aux_ptr);
  }
  cursor = (void *) ((FnPtr_004024c8_ptr_0) aux_ptr)(0, gt_u32_from_ptr(value2));
  offset = ((s32) value->u32_28) >> 1;
  if ((value->u32_28 & 1) == 0)
  {
    aux_ptr = GT_LOAD_P(void, value->voidptr_24);
  }
  else
  {
    aux_ptr = (void *) GenPmfLookupPtr(GT_LOAD_P(void, *((GT_PTR32(void) *) (cursor + offset))), GT_LOAD_P(void, value->voidptr_24));
  }
  ((FnPtr_004024c8_ptr_1) aux_ptr)(cursor + offset, value3);
  return;
}
