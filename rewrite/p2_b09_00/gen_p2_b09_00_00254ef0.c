/* GT PSP EBOOT 0x00254ef0 - leaf helper */
#include "p2_b09_00.h"
void gen_p2_b09_00_00254ef0(Arg0Object_892e96 *value, Arg1Object_9cb74c *value2, s32 *object3)
{
  Frame_00254ef0 frame;
  s32 state;
  LocalView_p2_b09_00_00254ef0_ptr *object_ptr;
  object_ptr = GT_LOAD_P(LocalView_p2_b09_00_00254ef0_ptr, value2->ptr_1c);
  if (GT_LOAD_P(LocalView_p2_b09_00_00254ef0_ptr, value2->ptr_1c) == 0)
  {
    if (GT_LOAD_P(LocalView_p2_b09_00_00254ef0_ptr, value2->ptr_18) == 0)
    {
      FUN_00257b7c(gen_str_004ab864);
      object_ptr = 0;
    }
    else
    {
      object_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2_b09_00_00254ef0_ptr, value2->ptr_18)->voidptr_c);
    }
  }
  if ((*object3) != 0)
  {
    state = object_ptr->s32_0;
    if (state == 0)
    {
      state = GT_LOAD_FN(Vcall_00254ef0_1, GT_LOAD_P(Vtable_00254ef0_obj1, ((LocalView_p2_b09_00_00254ef0_obj1 *) GT_LOAD_P(LocalView_p2_b09_00_00254ef0_ptr, value->ptr_38))->ptr_0)->ptr_8)(((LocalView_p2_b09_00_00254ef0_obj1 *) GT_LOAD_P(LocalView_p2_b09_00_00254ef0_ptr, value->ptr_38)));
      object_ptr->s32_0 = state;
      object_ptr = GT_LOAD_P(LocalView_p2_b09_00_00254ef0_ptr, value->ptr_38);
    }
    else
    {
      object_ptr = GT_LOAD_P(LocalView_p2_b09_00_00254ef0_ptr, value->ptr_38);
    }
    GT_LOAD_FN(Vcall_00254ef0_2, GT_LOAD_P(Vtable_00254ef0_ptr, object_ptr->ptr_0)->ptr_10)(frame.slot_20, object_ptr, state);
    if (GT_LOAD_P(LocalView_p2_b09_00_NestedView_00254ef0_2, frame.slot_20[0]) == 0)
    {
      FUN_00257b7c(gen_str_004ab878);
      state = 0;
    }
    else
    {
      state = GT_LOAD_P(LocalView_p2_b09_00_NestedView_00254ef0_2, frame.slot_20[0])->u32_0;
    }
    GT_LOAD_FN(Vcall_00254ef0_3, GT_LOAD_P(Vtable_00254ef0_ptr, *(GT_PTR32(Vtable_00254ef0_ptr) *) GT_LOAD_P(LocalView_p2_b09_00_NestedView_00254ef0_2, frame.slot_20[0]))->ptr_f4)(GT_LOAD_P(LocalView_p2_b09_00_NestedView_00254ef0_2, frame.slot_20[0]), object3);
    FUN_002579ec(frame.slot_20);
  }
  return;
}
