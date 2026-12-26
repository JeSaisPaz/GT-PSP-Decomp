/* GT PSP EBOOT 0x003e6e1c - leaf helper */
#include "p2r7_b15_00.h"
u32 p2r7_p2r7_b15_00_003e6e1c(Arg0Object_a8dcaf *value, u8 *object2, Arg2Object_682b06 *object3, u32 value4, void *value5)
{
  Frame_003e6e1c frame;
  s32 offset;
  s32 delta;
  void *aux_ptr;
  float result;
  float call_result;
  u32 out_value;
  void *cursor;
  (void) value4;
  result = FUN_0029e898(value5);
  call_result = FUN_0029e898((void *) (((u8 *) value5) + 4));
  aux_ptr = GT_LOAD_P(void, value->voidptr_14);
  delta = ((s32) value->u32_18) >> 1;
  if ((value->u32_18 & 1) != 0)
  {
    aux_ptr = (void *) GenPmfLookupPtr(GT_LOAD_P(void, *((GT_PTR32(void) *) (((u8 *) GT_LOAD_P(void, object3->voidptr_0)) + delta))), aux_ptr);
  }
  cursor = (void *) ((FnPtr_003e6e1c_ptr_0) aux_ptr)(object3->s32_0 + delta);
  offset = ((s32) value->u32_20) >> 1;
  if ((value->u32_20 & 1) == 0)
  {
    aux_ptr = GT_LOAD_P(void, value->voidptr_1c);
  }
  else
  {
    aux_ptr = (void *) GenPmfLookupPtr(GT_LOAD_P(void, *((GT_PTR32(void) *) (cursor + offset))), GT_LOAD_P(void, value->voidptr_1c));
  }
  out_value = ((FnPtr_003e6e1c_ptr_1) aux_ptr)(cursor + offset, result, call_result);
  FUN_00388564(frame.slot_40, out_value);
  if (((void *) object2) != frame.slot_40)
  {
    FUN_8cdc_00257ad8(object2, frame.slot_40[0]);
  }
  return FUN_002579ec(frame.slot_40);
}
