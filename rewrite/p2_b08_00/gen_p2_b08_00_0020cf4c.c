/* GT PSP EBOOT 0x0020cf4c - leaf helper */
#include "p2_b08_00.h"
void gen_p2_b08_00_0020cf4c(Arg0Object_533db7 *value, Arg1Object_f30047 *object2, float fvalue3)
{
  Frame_0020cf4c frame;
  s32 state;
  u32 *aux_ptr;
  GT_STORE_P(frame.slot_20 , frame.slot_2f);
  GT_STORE_P(frame.slot_28 , gen_arru8_00570fdc);
  frame.slot_24 = 0xffffffff;
  GT_STORE_P(frame.slot_2c , gen_tbl_004c99c0);
  GT_LOAD_FN(Vcall_0020cf4c_1, GT_LOAD_P(Vtable_0020cf4c_object2, object2->ptr_0)->ptr_8)(object2, &frame.slot_2c, gt_ptr_from_u32(*((u32 *) (((void *) object2) + 0x0))), fvalue3);
  aux_ptr = (void *) (GT_LOAD_P(u8, frame.slot_28) + (-0xc));
  GT_STORE_P(frame.slot_2c , gen_tbl_004c9990);
  if ((aux_ptr != gen_arru32_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_28) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(aux_ptr, &frame.slot_30);
  }
  value->u32_60 = (value->u32_60 & 0xfffeffff) | ((frame.slot_2f[0] & 1) << 0x10);
  return;
}
