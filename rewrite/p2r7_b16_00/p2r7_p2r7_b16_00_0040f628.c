/* GT PSP EBOOT 0x0040f628 - leaf helper */
#include "p2r7_b16_00.h"
void p2r7_p2r7_b16_00_0040f628(Arg0Object_a8dcaf *value, u8 *object2, Arg2Object_682b06 *object3)
{
  Frame_0040f628 frame;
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
  cursor = (void *) ((FnPtr_0040f628_ptr_0) temp_ptr)(object3->s32_0 + delta);
  offset = ((s32) value->u32_20) >> 1;
  if ((value->u32_20 & 1) == 0)
  {
    temp_ptr = GT_LOAD_P(void, value->voidptr_1c);
  }
  else
  {
    temp_ptr = (void *) GenPmfLookupPtr(GT_LOAD_P(void, *((GT_PTR32(void) *) (cursor + offset))), GT_LOAD_P(void, value->voidptr_1c));
  }
  aux_ptr = (void *) ((FnPtr_0040f628_ptr_1) temp_ptr)(cursor + offset);
  FUN_422e_001f6280(frame.slot_2c, aux_ptr);
  FUN_00408384(&frame.slot_30, frame.slot_2c);
  if (((void *) object2) != (&frame.slot_30))
  {
    FUN_00257ad8(object2, frame.slot_30);
  }
  FUN_002579ec(&frame.slot_30);
  FUN_001f5b74(frame.slot_2c);
  return;
}
