/* GT PSP EBOOT 0x0031ab50 - leaf helper */
#include "p2r5_b12_00.h"
u32 p2r5_p2r5_b12_00_0031ab50(Arg0Object_eea2b7 *object, u32 value2)
{
  Frame_0031ab50 frame;
  s32 state;
  u32 *aux_ptr;
  LocalView_p2r5_b12_00_0031ab50_ptr2 *object_ptr;
  s32 offset;
  if (GT_LOAD_P(void, object->voidptr_0) != 0)
  {
    GT_LOAD_FN(Vcall_0031ab50_1, GT_LOAD_P(Vtable_0031ab50_obj1, ((LocalView_p2r5_b12_00_0031ab50_obj1 *) GT_LOAD_P(void, object->voidptr_0))->ptr_0)->ptr_4)(((LocalView_p2r5_b12_00_0031ab50_obj1 *) GT_LOAD_P(void, object->voidptr_0)), gt_ptr_from_u32(value2));
  }
  if (object->s32_8 != 0)
  {
    thunk_FUN_5ca4_0035dfc0(object->s32_8);
  }
  object->s32_4 = 1;
  object->s32_8 = 0;
  frame.slot_38 = 0;
  frame.slot_34 = 0;
  frame.slot_30 = 0;
  frame.slot_2c = 0;
  frame.slot_28 = 0;
  frame.slot_24 = 0;
  frame.slot_20 = 0;
  GT_STORE_P(frame.slot_3c , object);
  or_reserve_0044b32c(&frame.slot_28, 100);
  state = FUN_00334568(&frame.slot_3c, value2);
  object->s32_0 = state;
  if (state != 0)
  {
    state = object->s32_4;
    aux_ptr = FUN_0036061c(state << 3);
    if (state != 0)
    {
      offset = 0;
      object_ptr = (void *) aux_ptr;
      do
      {
        offset = offset + 1;
        object_ptr->u32_0 = 0xffffffff;
        object_ptr->u32_4 = 0xffffffff;
        object_ptr = ((void *) object_ptr) + 8;
      }
      while (state != offset);
    }
    GT_STORE_P(object->ptr_8 , (void *) ((void *) aux_ptr));
  }
  state = object->s32_0;
  FUN_0044b218(frame.slot_28, frame.slot_24, frame.slot_40);
  if (frame.slot_28 != 0)
  {
    FUN_00331254((s32) ((__INTPTR_TYPE__) frame.slot_28));
  }
  return (u8) (state != 0);
}
