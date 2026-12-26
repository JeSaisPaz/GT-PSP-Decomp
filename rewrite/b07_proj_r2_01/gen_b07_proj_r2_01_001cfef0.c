/* GT PSP EBOOT 0x001cfef0 - leaf helper */
#include "b07_proj_r2_01.h"
void gen_b07_proj_r2_01_001cfef0(Arg0Object_30b5b8 *value, Arg1Object_16fc61 *object2, float fvalue3)
{
  Frame_001cfef0 frame;
  s32 state;
  u32 *aux_ptr;
  GT_STORE_P(frame.slot_20 , frame.slot_2f);
  GT_STORE_P(frame.slot_28 , gen_arru8_00570fdc);
  frame.slot_24 = 0xffffffff;
  GT_STORE_P(frame.slot_2c , gen_tbl_004c99c0);
  GT_LOAD_FN(Vcall_001cfef0_1, GT_LOAD_P(Vtable_001cfef0_object2, object2->ptr_0)->ptr_8)(object2, &frame.slot_2c, gt_ptr_from_u32(*((u32 *) (((void *) object2) + 0x0))), fvalue3);
  aux_ptr = (void *) (GT_LOAD_P(u8, frame.slot_28) + (-0xc));
  GT_STORE_P(frame.slot_2c , gen_tbl_004c9990);
  if ((aux_ptr != gen_arru32_00570fd0) && ((state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_28) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(aux_ptr, &frame.slot_30);
  }
  value->u32_14c = (value->u32_14c & 0xffffffdf) | ((frame.slot_2f[0] & 1) << 5);
  return;
}
