/* GT PSP EBOOT 0x0040f080 - leaf helper */
#include "p2r9g_b16_00.h"
u32 p2r9g_p2r9g_b16_00_0040f080(Arg0Object_a8dcaf *value, u8 *object2, Arg2Object_682b06 *object3)
{
  Frame_0040f080 frame;
  s32 offset;
  LocalView_p2r9g_b16_00_0040f080_tmp2 *object_ptr;
  void *aux_ptr;
  u8 *temp_ptr;
  aux_ptr = (void *) GT_LOAD_P(void, value->voidptr_14);
  temp_ptr = (u8 *) ((__INTPTR_TYPE__) (((s32) value->u32_18) >> 1));
  if ((value->u32_18 & 1) != 0)
  {
    aux_ptr = (void *) ((__INTPTR_TYPE__) GenPmfLookupPtr(GT_LOAD_P(void, *((GT_PTR32(void) *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) GT_LOAD_P(void, object3->voidptr_0)) + (u32) (__UINTPTR_TYPE__) temp_ptr))))), aux_ptr));
  }
  object_ptr = (void *) ((__INTPTR_TYPE__) ((FnPtr_0040f080_ptr_0) aux_ptr)(((void *) temp_ptr) + object3->s32_0));
  offset = ((s32) value->u32_20) >> 1;
  if ((value->u32_20 & 1) == 0)
  {
    aux_ptr = (void *) GT_LOAD_P(void, value->voidptr_1c);
  }
  else
  {
    aux_ptr = (void *) ((__INTPTR_TYPE__) GenPmfLookupPtr(GT_LOAD_P(void, *((GT_PTR32(void) *) (((void *) object_ptr) + offset))), GT_LOAD_P(void, value->voidptr_1c)));
  }
  object_ptr = (void *) ((__INTPTR_TYPE__) ((FnPtr_0040f080_ptr_1) aux_ptr)(((void *) object_ptr) + offset));
  FUN_6c6e_0016018c(frame.slot_30, object_ptr);
  frame.slot_20 = object_ptr->u32_10;
  FUN_003ebe64(frame.slot_40, frame.slot_30);
  if (((void *) object2) != frame.slot_40)
  {
    FUN_00257ad8(object2, frame.slot_40[0]);
  }
  return FUN_002579ec(frame.slot_40);
}
