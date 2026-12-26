/* GT PSP EBOOT 0x00171f1c - leaf helper */
#include "b05_ui_01.h"
void gen_b05_ui_01_00171f1c(void *value, Arg1Object_030a74 *object2, u32 value3, float fvalue4)
{
  Frame_00171f1c frame;
  s32 state;
  u32 *aux_ptr;
  GT_STORE_P(frame.slot_30 , gen_arru8_00570fdc);
  frame.slot_2c = 0xffffffff;
  GT_STORE_P(frame.slot_34 , gen_tbl_004c9a08);
  GT_STORE_P(frame.slot_28 , frame.slot_3c);
  GT_LOAD_FN(Vcall_00171f1c_1, GT_LOAD_P(Vtable_00171f1c_object2, object2->ptr_0)->ptr_8)(object2, &frame.slot_34, gt_ptr_from_u32(value3), fvalue4);
  aux_ptr = (void *) (GT_LOAD_P(u8, frame.slot_30) + (-0xc));
  GT_STORE_P(frame.slot_34 , gen_tbl_004c9990);
  if ((aux_ptr != gen_arru32_00570fd0) && ((state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_30) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(aux_ptr, frame.slot_40);
  }
  FUN_b3b3_00170698(value, frame.slot_3c);
  return;
}
