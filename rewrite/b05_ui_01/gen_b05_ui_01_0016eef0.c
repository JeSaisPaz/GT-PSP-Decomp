/* GT PSP EBOOT 0x0016eef0 - leaf helper */
#include "b05_ui_01.h"
void gen_b05_ui_01_0016eef0(u32 value, Arg1Object_3f2cae *object2, u32 value3, float fvalue4)
{
  Frame_0016eef0 frame;
  s32 state;
  u32 *aux_ptr;
  GT_STORE_P(frame.slot_34 , gen_arru8_00570fdc);
  frame.slot_30 = 0xffffffff;
  GT_STORE_P(frame.slot_38 , gen_tbl_004c99f0);
  GT_STORE_P(frame.slot_2c , frame.slot_3c);
  GT_LOAD_FN(Vcall_0016eef0_1, GT_LOAD_P(Vtable_0016eef0_object2, object2->ptr_0)->ptr_8)(object2, &frame.slot_38, gt_ptr_from_u32(value3), fvalue4);
  aux_ptr = (void *) (GT_LOAD_P(u8, frame.slot_34) + (-0xc));
  GT_STORE_P(frame.slot_38 , gen_tbl_004c9990);
  if ((aux_ptr != gen_arru32_00570fd0) && ((state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_34) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(aux_ptr, frame.slot_40);
  }
  FUN_edd0_00162e24(value, 0, frame.slot_3c);
  return;
}
