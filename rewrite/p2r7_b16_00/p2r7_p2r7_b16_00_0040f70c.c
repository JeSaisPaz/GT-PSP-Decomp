/* GT PSP EBOOT 0x0040f70c - leaf helper */
#include "p2r7_b16_00.h"
void p2r7_p2r7_b16_00_0040f70c(Arg0Object_a8f84a *value, Arg1Object_682b06 *object2, u32 value3)
{
  Frame_0040f70c frame;
  s32 offset;
  s32 delta;
  void *aux_ptr;
  void *cursor;
  aux_ptr = GT_LOAD_P(void, value->voidptr_14);
  delta = ((s32) value->u32_18) >> 1;
  if ((value->u32_18 & 1) != 0)
  {
    aux_ptr = (void *) GenPmfLookupPtr(GT_LOAD_P(void, *((GT_PTR32(void) *) (((u8 *) GT_LOAD_P(void, object2->voidptr_0)) + delta))), aux_ptr);
  }
  cursor = (void *) ((FnPtr_0040f70c_ptr_0) aux_ptr)(object2->s32_0 + delta);
  offset = ((s32) value->u32_28) >> 1;
  if ((value->u32_28 & 1) == 0)
  {
    aux_ptr = GT_LOAD_P(void, value->voidptr_24);
  }
  else
  {
    aux_ptr = (void *) GenPmfLookupPtr(GT_LOAD_P(void, *((GT_PTR32(void) *) (cursor + offset))), GT_LOAD_P(void, value->voidptr_24));
  }
  FUN_004083c4(frame.slot_20, value3);
  ((FnPtr_0040f70c_ptr_1) aux_ptr)(cursor + offset, frame.slot_20);
  FUN_001f5b74(frame.slot_20);
  return;
}
