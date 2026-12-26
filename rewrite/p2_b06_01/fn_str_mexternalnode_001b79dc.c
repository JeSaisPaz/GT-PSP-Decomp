/* GT PSP EBOOT 0x001b79dc - leaf helper */
#include "p2_b06_01.h"
void fn_str_mexternalnode_001b79dc(Arg0Object_2c102a *value, s32 *object2)
{
  Frame_001b79dc frame;
  void *aux_ptr;
  s32 state;
  LocalView_p2_b06_01_001b79dc_tmp3 *object_ptr;
  object_ptr = GT_LOAD_P(LocalView_p2_b06_01_001b79dc_tmp3, value->ptr_5c);
  if (object_ptr == 0)
  {
    object_ptr = FUN_00257c20(0x240, 4);
    GT_STORE_P(object_ptr->ptr_10 , (void *) (&object_ptr->u32_4));
    object_ptr->u32_14 = 0;
    object_ptr->u32_4 = 0;
    object_ptr->u32_8 = 0;
    GT_STORE_P(object_ptr->ptr_c , (void *) (&object_ptr->u32_4));
    GT_STORE_P(value->ptr_5c , object_ptr);
  }
  state = *object2;
  if (state == 0)
  {
    FUN_00257b7c(gen_str_004a1ce4);
  }
  aux_ptr = FUN_d37e_00277cc0(state);
  FUN_422e_0026572c(frame.slot_38, aux_ptr);
  thunk_FUN_00257a78(frame.slot_34, object2);
  frame.slot_30 = FUN_003fa9fc(object_ptr, frame.slot_38);
  FUN_002579ec(frame.slot_34);
  FUN_00265d68(frame.slot_38);
  return;
}
