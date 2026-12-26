/* GT PSP EBOOT 0x00408518 - leaf helper */
#include "p2r7_b16_00.h"
void p2r7_p2r7_b16_00_00408518(Arg0Object_a8dcaf *value, u32 value2, Arg2Object_682b06 *object3, u32 value4, void *value5)
{
  Frame_00408518 frame;
  u32 result;
  s32 offset;
  s32 delta;
  void *aux_ptr;
  void *cursor;
  (void) value2;
  (void) value4;
  result = FUN_0029ea30(value5);
  FUN_001f6424(frame.slot_30, (void *) (((u8 *) value5) + 4));
  aux_ptr = GT_LOAD_P(void, value->voidptr_14);
  delta = ((s32) value->u32_18) >> 1;
  if ((value->u32_18 & 1) != 0)
  {
    aux_ptr = (void *) GenPmfLookupPtr(GT_LOAD_P(void, *((GT_PTR32(void) *) (((u8 *) GT_LOAD_P(void, object3->voidptr_0)) + delta))), aux_ptr);
  }
  cursor = (void *) ((FnPtr_00408518_ptr_0) aux_ptr)(object3->s32_0 + delta);
  offset = ((s32) value->u32_20) >> 1;
  if ((value->u32_20 & 1) == 0)
  {
    aux_ptr = GT_LOAD_P(void, value->voidptr_1c);
  }
  else
  {
    aux_ptr = (void *) GenPmfLookupPtr(GT_LOAD_P(void, *((GT_PTR32(void) *) (cursor + offset))), GT_LOAD_P(void, value->voidptr_1c));
  }
  ((FnPtr_00408518_ptr_1) aux_ptr)(cursor + offset, result, frame.slot_30);
  FUN_001f5b74(frame.slot_30);
  return;
}
