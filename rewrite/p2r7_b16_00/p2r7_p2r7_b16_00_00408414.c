/* GT PSP EBOOT 0x00408414 - leaf helper */
#include "p2r7_b16_00.h"
void p2r7_p2r7_b16_00_00408414(Arg0Object_a8dcaf *value, u8 *object2, Arg2Object_682b06 *object3, u32 value4, void *value5)
{
  Frame_00408414 frame;
  void *aux_ptr;
  s32 offset;
  s32 delta;
  void *temp_ptr;
  void *call_ptr;
  void *cursor;
  (void) value4;
  aux_ptr = FUN_374c_0029ea30(value5);
  temp_ptr = GT_LOAD_P(void, value->voidptr_14);
  delta = ((s32) value->u32_18) >> 1;
  if ((value->u32_18 & 1) != 0)
  {
    temp_ptr = (void *) GenPmfLookupPtr(GT_LOAD_P(void, *((GT_PTR32(void) *) (((u8 *) GT_LOAD_P(void, object3->voidptr_0)) + delta))), temp_ptr);
  }
  cursor = (void *) ((FnPtr_00408414_ptr_0) temp_ptr)(object3->s32_0 + delta);
  offset = ((s32) value->u32_20) >> 1;
  if ((value->u32_20 & 1) == 0)
  {
    temp_ptr = GT_LOAD_P(void, value->voidptr_1c);
  }
  else
  {
    temp_ptr = (void *) GenPmfLookupPtr(GT_LOAD_P(void, *((GT_PTR32(void) *) (cursor + offset))), GT_LOAD_P(void, value->voidptr_1c));
  }
  call_ptr = (void *) ((FnPtr_00408414_ptr_1) temp_ptr)(cursor + offset, aux_ptr);
  FUN_422e_001f6280(frame.slot_3c, call_ptr);
  FUN_00408384(&frame.slot_40, frame.slot_3c);
  if (((void *) object2) != (&frame.slot_40))
  {
    FUN_00257ad8(object2, frame.slot_40);
  }
  FUN_002579ec(&frame.slot_40);
  FUN_001f5b74(frame.slot_3c);
  return;
}
