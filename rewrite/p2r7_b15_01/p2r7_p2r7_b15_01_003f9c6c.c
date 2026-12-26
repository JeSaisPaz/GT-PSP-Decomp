/* GT PSP EBOOT 0x003f9c6c - leaf helper */
#include "p2r7_b15_01.h"
u32 p2r7_p2r7_b15_01_003f9c6c(Arg0Object_a8dcaf *value, u32 *object2, Arg2Object_682b06 *object3)
{
  Frame_003f9c6c frame;
  void *aux_ptr;
  s32 offset;
  s32 delta;
  void *temp_ptr;
  void *cursor;
  temp_ptr = GT_LOAD_P(void, value->voidptr_14);
  delta = ((s32) value->u32_18) >> 1;
  if ((value->u32_18 & 1) != 0)
  {
    temp_ptr = (void *) GenPmfLookupPtr(GT_LOAD_P(void, *((GT_PTR32(void) *) (((u8 *) GT_LOAD_P(void, object3->voidptr_0)) + delta))), temp_ptr);
  }
  cursor = (void *) ((FnPtr_003f9c6c_ptr_0) temp_ptr)(object3->s32_0 + delta);
  offset = ((s32) value->u32_20) >> 1;
  if ((value->u32_20 & 1) == 0)
  {
    temp_ptr = GT_LOAD_P(void, value->voidptr_1c);
  }
  else
  {
    temp_ptr = (void *) GenPmfLookupPtr(GT_LOAD_P(void, *((GT_PTR32(void) *) (cursor + offset))), GT_LOAD_P(void, value->voidptr_1c));
  }
  aux_ptr = (void *) ((FnPtr_003f9c6c_ptr_1) temp_ptr)(cursor + offset);
  thunk_FUN_422e_00272abc(frame.slot_20, aux_ptr);
  FUN_003f3c60(frame.slot_1c, frame.slot_20);
  if (object2 != frame.slot_1c)
  {
    FUN_8cdc_00257ad8(object2, frame.slot_1c[0]);
  }
  FUN_002579ec(frame.slot_1c);
  return FUN_002579ec(frame.slot_20);
}
