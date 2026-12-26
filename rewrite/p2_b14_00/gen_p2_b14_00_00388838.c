/* GT PSP EBOOT 0x00388838 - leaf helper */
#include "p2_b14_00.h"
void gen_p2_b14_00_00388838(u32 value, u32 value2, Arg2Object_29a010 *object3, Arg3Object_cd63f9 *object4, Arg3Object_cd63f9 *object5)
{
  Frame_00388838 frame;
  LocalView_p2_b14_00_00388838_ptr *object_ptr;
  GenCode aux_ptr;
  s32 state;
  u32 word;
  u32 data_word;
  u32 field_value;
  u32 raw_word;
  (void) value2;
  aux_ptr = (void *) ((GenCode ) GT_LOAD_P(void, object3->voidptr_0));
  state = object3->u32_4;
  field_value = object4->u32_0;
  raw_word = object5->u32_0;
  word = object4->u32_4;
  data_word = object5->u32_4;
  frame.slot_40 = value;
  FUN_888e_00265b3c(frame.slot_48, gt_ptr_from_u32(value2));
  object_ptr = FUN_00257c20(0x2c, 4);
  FUN_00294220(object_ptr, frame.slot_48);
  GT_STORE_P(object_ptr->ptr_0 , gen_tbl_004ba938);
  if (aux_ptr == ((void *) gen_func_003827ac))
  {
    if (state != 0)
    {
      object_ptr->u32_18 = state;
      goto label_1;
    }
    aux_ptr = (GenCode ) gen_func_003827ac;
    state = 0;
  }
  object_ptr->u32_18 = state;
  label_1:
  GT_STORE_P(object_ptr->ptr_14 , aux_ptr);

  object_ptr->u32_20 = word;
  object_ptr->u32_1c = field_value;
  object_ptr->u32_28 = data_word;
  object_ptr->u32_24 = raw_word;
  FUN_00265d68(frame.slot_48);
  GT_STORE_P(frame.slot_50 , object_ptr);
  thunk_FUN_6c6e_00259414(frame.slot_4c, &frame.slot_50);
  FUN_3e18_fixff27b9_002785c8(frame.slot_40, frame.slot_4c);
  FUN_002579ec(frame.slot_4c);
  return;
}
