/* GT PSP EBOOT 0x00403b50 - leaf helper */
#include "p2r7_b16_00.h"
void p2r7_p2r7_b16_00_00403b50(Arg0Object_a8dcaf *value, u32 *object2, Arg2Object_682b06 *object3)
{
  Frame_00403b50 frame;
  s32 offset;
  s32 delta;
  void *aux_ptr;
  void *temp_ptr;
  void *cursor;
  s32 state;
  temp_ptr = GT_LOAD_P(void, value->voidptr_14);
  offset = ((s32) value->u32_18) >> 1;
  if ((value->u32_18 & 1) != 0)
  {
    temp_ptr = (void *) GenPmfLookupPtr(GT_LOAD_P(void, *((GT_PTR32(void) *) (((u8 *) GT_LOAD_P(void, object3->voidptr_0)) + offset))), temp_ptr);
  }
  cursor = (void *) ((FnPtr_00403b50_ptr_0) temp_ptr)(object3->s32_0 + offset);
  delta = ((s32) value->u32_20) >> 1;
  if ((value->u32_20 & 1) == 0)
  {
    temp_ptr = GT_LOAD_P(void, value->voidptr_1c);
  }
  else
  {
    temp_ptr = (void *) GenPmfLookupPtr(GT_LOAD_P(void, *((GT_PTR32(void) *) (cursor + delta))), GT_LOAD_P(void, value->voidptr_1c));
  }
  aux_ptr = (void *) ((FnPtr_00403b50_ptr_1) temp_ptr)(cursor + delta);
  FUN_422e_00384f44(&frame.slot_1c, aux_ptr);
  FUN_003e5eec(frame.slot_18, &frame.slot_1c);
  if (object2 != frame.slot_18)
  {
    FUN_8cdc_00257ad8(object2, frame.slot_18[0]);
  }
  FUN_002579ec(frame.slot_18);
  if (((GT_LOAD_P(u8, frame.slot_1c) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_1c) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_1c) + (-0xc), frame.slot_20);
  }
  return;
}
