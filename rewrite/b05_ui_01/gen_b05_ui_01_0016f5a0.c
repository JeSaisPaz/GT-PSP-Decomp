/* GT PSP EBOOT 0x0016f5a0 - leaf helper */
#include "b05_ui_01.h"
void gen_b05_ui_01_0016f5a0(u32 value, Arg1Object_b0b882 *object2, u32 value3, float fvalue4)
{
  Frame_0016f5a0 frame;
  s32 state;
  u32 *aux_ptr;
  GT_STORE_P(frame.slot_38 , gen_arru8_00570fdc);
  frame.slot_34 = 0xffffffff;
  GT_STORE_P(frame.slot_3c , gen_tbl_004c9a20);
  frame.slot_4c = 0;
  frame.slot_48 = 0;
  frame.slot_44 = 0;
  frame.slot_40 = 0;
  GT_STORE_P(frame.slot_30 , &frame.slot_4c);
  GT_LOAD_FN(Vcall_0016f5a0_1, GT_LOAD_P(Vtable_0016f5a0_object2, object2->ptr_0)->ptr_8)(object2, &frame.slot_3c, gt_ptr_from_u32(value3), fvalue4);
  aux_ptr = (void *) (GT_LOAD_P(u8, frame.slot_38) + (-0xc));
  GT_STORE_P(frame.slot_3c , gen_tbl_004c9990);
  if ((aux_ptr != gen_arru32_00570fd0) && ((state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_38) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(aux_ptr, frame.slot_50);
  }
  FUN_00165064(value, &frame.slot_4c);
  return;
}
