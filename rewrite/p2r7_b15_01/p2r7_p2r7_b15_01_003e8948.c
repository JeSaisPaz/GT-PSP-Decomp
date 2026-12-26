/* GT PSP EBOOT 0x003e8948 - leaf helper */
#include "p2r7_b15_01.h"
u32 p2r7_p2r7_b15_01_003e8948(Arg0Object_a8dcaf *value, u8 *object2, Arg2Object_682b06 *object3, u32 value4, void *value5)
{
  Frame_003e8948 frame;
  u32 result;
  LocalView_p2r7_b15_01_003e8948_ptr *object_ptr;
  s32 offset;
  s32 delta;
  void *aux_ptr;
  void *cursor;
  (void) value4;
  result = FUN_0029ea30(value5);
  aux_ptr = GT_LOAD_P(void, value->voidptr_14);
  delta = ((s32) value->u32_18) >> 1;
  if ((value->u32_18 & 1) != 0)
  {
    aux_ptr = (void *) GenPmfLookupPtr(GT_LOAD_P(void, *((GT_PTR32(void) *) (((u8 *) GT_LOAD_P(void, object3->voidptr_0)) + delta))), aux_ptr);
  }
  cursor = (void *) ((FnPtr_003e8948_ptr2_0) aux_ptr)(object3->s32_0 + delta);
  offset = ((s32) value->u32_20) >> 1;
  if ((value->u32_20 & 1) == 0)
  {
    aux_ptr = GT_LOAD_P(void, value->voidptr_1c);
  }
  else
  {
    aux_ptr = (void *) GenPmfLookupPtr(GT_LOAD_P(void, *((GT_PTR32(void) *) (cursor + offset))), GT_LOAD_P(void, value->voidptr_1c));
  }
  object_ptr = (void *) ((FnPtr_003e8948_ptr2_1) aux_ptr)(cursor + offset, result);
  frame.slot_2c = object_ptr->u32_0;
  frame.slot_28 = object_ptr->u32_4;
  FUN_9900_003e50d8(&frame.slot_30, &frame.slot_2c);
  if (((void *) object2) != (&frame.slot_30))
  {
    FUN_00257ad8(object2, frame.slot_30);
  }
  return FUN_002579ec(&frame.slot_30);
}
