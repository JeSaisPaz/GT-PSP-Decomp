/* GT PSP EBOOT 0x003e78d8 - leaf helper */
#include "p2r7_b15_00.h"
void p2r7_p2r7_b15_00_003e78d8(Arg0Object_a8f84a *value, Arg1Object_682b06 *object2, u32 value3)
{
  Frame_003e78d8 frame;
  s32 offset;
  s32 delta;
  void *aux_ptr;
  void *cursor;
  s32 state;
  aux_ptr = GT_LOAD_P(void, value->voidptr_14);
  delta = ((s32) value->u32_18) >> 1;
  if ((value->u32_18 & 1) != 0)
  {
    aux_ptr = (void *) GenPmfLookupPtr(GT_LOAD_P(void, *((GT_PTR32(void) *) (((u8 *) GT_LOAD_P(void, object2->voidptr_0)) + delta))), aux_ptr);
  }
  cursor = (void *) ((FnPtr_003e78d8_ptr_0) aux_ptr)(object2->s32_0 + delta);
  offset = ((s32) value->u32_28) >> 1;
  if ((value->u32_28 & 1) == 0)
  {
    aux_ptr = GT_LOAD_P(void, value->voidptr_24);
  }
  else
  {
    aux_ptr = (void *) GenPmfLookupPtr(GT_LOAD_P(void, *((GT_PTR32(void) *) (cursor + offset))), GT_LOAD_P(void, value->voidptr_24));
  }
  FUN_003e5070(frame.slot_2c, value3);
  ((FnPtr_003e78d8_ptr_1) aux_ptr)(cursor + offset, frame.slot_2c);
  if (((GT_LOAD_P(u8, frame.slot_2c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_2c[0]) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_2c[0]) + (-0xc), frame.slot_30);
  }
  return;
}
