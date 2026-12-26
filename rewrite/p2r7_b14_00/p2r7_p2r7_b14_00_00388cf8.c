/* GT PSP EBOOT 0x00388cf8 - leaf helper */
#include "p2r7_b14_00.h"
u32 p2r7_p2r7_b14_00_00388cf8(Arg0Object_a8dcaf *value, u8 *object2, Arg2Object_682b06 *object3)
{
  Frame_00388cf8 frame;
  s32 offset;
  s32 delta;
  void *aux_ptr;
  float result;
  void *cursor;
  aux_ptr = GT_LOAD_P(void, value->voidptr_14);
  delta = ((s32) value->u32_18) >> 1;
  if ((value->u32_18 & 1) != 0)
  {
    aux_ptr = (void *) GenPmfLookupPtr(GT_LOAD_P(void, *((GT_PTR32(void) *) (((u8 *) GT_LOAD_P(void, object3->voidptr_0)) + delta))), aux_ptr);
  }
  cursor = (void *) ((FnPtr_00388cf8_ptr_0) aux_ptr)(object3->s32_0 + delta);
  offset = ((s32) value->u32_20) >> 1;
  if ((value->u32_20 & 1) == 0)
  {
    aux_ptr = GT_LOAD_P(void, value->voidptr_1c);
  }
  else
  {
    aux_ptr = (void *) GenPmfLookupPtr(GT_LOAD_P(void, *((GT_PTR32(void) *) (cursor + offset))), GT_LOAD_P(void, value->voidptr_1c));
  }
  result = ((FnPtr_00388cf8_ptr_1) aux_ptr)(cursor + offset);
  FUN_003885ac(frame.slot_20, result);
  if (((void *) object2) != frame.slot_20)
  {
    FUN_8cdc_00257ad8(object2, frame.slot_20[0]);
  }
  return FUN_002579ec(frame.slot_20);
}
