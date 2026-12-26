/* GT PSP EBOOT 0x00206a60 - leaf helper */
#include "p2_b08_00.h"
void gen_p2_b08_00_00206a60(Arg0Object_95caeb *value, Arg1Object_e9bb48 *object2, float fvalue3)
{
  Frame_00206a60 frame;
  s32 state;
  u32 *aux_ptr;
  GT_STORE_P(frame.slot_1c , &frame.slot_2c);
  GT_STORE_P(frame.slot_24 , gen_arru8_00570fdc);
  frame.slot_20 = 0xffffffff;
  GT_STORE_P(frame.slot_28 , gen_tbl_004c9978);
  GT_LOAD_FN(Vcall_00206a60_1, GT_LOAD_P(Vtable_00206a60_object2, object2->ptr_0)->ptr_8)(object2, &frame.slot_28, gt_ptr_from_u32(*((u32 *) (((void *) object2) + 0x0))), fvalue3);
  aux_ptr = (void *) (GT_LOAD_P(u8, frame.slot_24) + (-0xc));
  GT_STORE_P(frame.slot_28 , gen_tbl_004c9990);
  if ((aux_ptr != gen_arru32_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_24) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(aux_ptr, frame.slot_30);
  }
  value->u32_1a0 = (value->u32_1a0 & 0xffffff3f) | ((frame.slot_2c & 3) << 6);
  return;
}
