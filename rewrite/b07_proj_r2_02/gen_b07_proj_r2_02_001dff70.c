/* GT PSP EBOOT 0x001dff70 - leaf helper */
#include "b07_proj_r2_02.h"
void gen_b07_proj_r2_02_001dff70(u32 value, Arg1Object_96efdb *object2, float fvalue3)
{
  Frame_001dff70 frame;
  s32 state;
  u32 *aux_ptr;
  GT_STORE_P(frame.slot_18 , &frame.slot_2c);
  GT_STORE_P(frame.slot_20 , gen_arru8_00570fdc);
  frame.slot_1c = 0xffffffff;
  GT_STORE_P(frame.slot_24 , gen_tbl_004c9a08);
  GT_LOAD_FN(Vcall_001dff70_1, GT_LOAD_P(Vtable_001dff70_object2, object2->ptr_0)->ptr_8)(object2, &frame.slot_24, gt_ptr_from_u32(*((u32 *) (((void *) object2) + 0x0))), fvalue3);
  aux_ptr = (void *) (GT_LOAD_P(u8, frame.slot_20) + (-0xc));
  GT_STORE_P(frame.slot_24 , gen_tbl_004c9990);
  if ((aux_ptr != gen_arru32_00570fd0) && ((state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_20) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(aux_ptr, frame.slot_30);
  }
  FUN_001dc270(value, gt_fpu_trunc_w(frame.slot_2c), gt_fpu_trunc_w(frame.slot_28));
  return;
}
