/* GT PSP EBOOT 0x004229c8 - leaf helper */
#include "p2r7_b16_01.h"
u32 p2r7_p2r7_b16_01_004229c8(Arg0Object_a8dcaf *value, u8 *object2, Arg2Object_682b06 *object3, u32 value4, void *value5)
{
  Frame_004229c8 frame;
  u32 result;
  s32 offset;
  s32 delta;
  void *aux_ptr;
  void *cursor;
  (void) value4;
  thunk_FUN_422e_00272abc(frame.slot_2c, value5);
  aux_ptr = GT_LOAD_P(void, value->voidptr_14);
  delta = ((s32) value->u32_18) >> 1;
  if ((value->u32_18 & 1) != 0)
  {
    aux_ptr = (void *) GenPmfLookupPtr(GT_LOAD_P(void, *((GT_PTR32(void) *) (((u8 *) GT_LOAD_P(void, object3->voidptr_0)) + delta))), aux_ptr);
  }
  cursor = (void *) ((FnPtr_004229c8_ptr_0) aux_ptr)(object3->s32_0 + delta);
  offset = ((s32) value->u32_20) >> 1;
  if ((value->u32_20 & 1) == 0)
  {
    aux_ptr = GT_LOAD_P(void, value->voidptr_1c);
  }
  else
  {
    aux_ptr = (void *) GenPmfLookupPtr(GT_LOAD_P(void, *((GT_PTR32(void) *) (cursor + offset))), GT_LOAD_P(void, value->voidptr_1c));
  }
  result = ((FnPtr_004229c8_ptr_1) aux_ptr)(cursor + offset, frame.slot_2c);
  FUN_00388564(&frame.slot_30, result);
  if (((void *) object2) != (&frame.slot_30))
  {
    FUN_00257ad8(object2, frame.slot_30);
  }
  FUN_002579ec(&frame.slot_30);
  return FUN_002579ec(frame.slot_2c);
}
