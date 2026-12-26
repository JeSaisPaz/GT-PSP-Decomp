/* GT PSP EBOOT 0x0042226c - leaf helper */
#include "p2r7_b16_01.h"
u32 p2r7_p2r7_b16_01_0042226c(Arg0Object_a8dcaf *value, u32 value2, Arg2Object_682b06 *object3, u32 value4, void *value5)
{
  Frame_0042226c frame;
  s32 offset;
  s32 delta;
  void *aux_ptr;
  void *cursor;
  (void) value2;
  (void) value4;
  thunk_FUN_422e_00272abc(frame.slot_20, value5);
  aux_ptr = GT_LOAD_P(void, value->voidptr_14);
  delta = ((s32) value->u32_18) >> 1;
  if ((value->u32_18 & 1) != 0)
  {
    aux_ptr = (void *) GenPmfLookupPtr(GT_LOAD_P(void, *((GT_PTR32(void) *) (((u8 *) GT_LOAD_P(void, object3->voidptr_0)) + delta))), aux_ptr);
  }
  cursor = (void *) ((FnPtr_0042226c_ptr_0) aux_ptr)(object3->s32_0 + delta);
  offset = ((s32) value->u32_20) >> 1;
  if ((value->u32_20 & 1) == 0)
  {
    aux_ptr = GT_LOAD_P(void, value->voidptr_1c);
  }
  else
  {
    aux_ptr = (void *) GenPmfLookupPtr(GT_LOAD_P(void, *((GT_PTR32(void) *) (cursor + offset))), GT_LOAD_P(void, value->voidptr_1c));
  }
  ((FnPtr_0042226c_ptr_1) aux_ptr)(cursor + offset, frame.slot_20);
  return FUN_002579ec(frame.slot_20);
}
