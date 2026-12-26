/* GT PSP EBOOT 0x0016f2b4 - leaf helper */
#include "b05_ui_01.h"
void gen_b05_ui_01_0016f2b4(Arg0Object_06e020 *value, Arg1Object_4019b1 *object2, float fvalue3)
{
  Frame_0016f2b4 frame;
  s32 state;
  u32 *aux_ptr;
  GT_STORE_P(frame.slot_1c , &frame.slot_2c);
  GT_STORE_P(frame.slot_24 , gen_arru8_00570fdc);
  frame.slot_20 = 0xffffffff;
  GT_STORE_P(frame.slot_28 , gen_tbl_004c99f0);
  GT_LOAD_FN(Vcall_0016f2b4_1, GT_LOAD_P(Vtable_0016f2b4_object2, object2->ptr_0)->ptr_8)(object2, &frame.slot_28, gt_ptr_from_u32(*((u32 *) (((void *) object2) + 0x0))), fvalue3);
  aux_ptr = (void *) (GT_LOAD_P(u8, frame.slot_24) + (-0xc));
  GT_STORE_P(frame.slot_28 , gen_tbl_004c9990);
  if ((aux_ptr != gen_arru32_00570fd0) && ((state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_24) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(aux_ptr, frame.slot_30);
  }
  value->f32_dc = GenBitsF32((u32) frame.slot_2c);
  return;
}
