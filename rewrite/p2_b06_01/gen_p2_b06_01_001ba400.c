/* GT PSP EBOOT 0x001ba400 - leaf helper */
#include "p2_b06_01.h"
void gen_p2_b06_01_001ba400(Arg0Object_533db7 *value, Arg1Object_fac173 *object2, float fvalue3)
{
  Frame_001ba400 frame;
  s32 state;
  u32 *aux_ptr;
  GT_STORE_P(frame.slot_20 , frame.slot_2f);
  GT_STORE_P(frame.slot_28 , gen_arru8_00570fdc);
  frame.slot_24 = 0xffffffff;
  GT_STORE_P(frame.slot_2c , gen_tbl_004c99c0);
  GT_LOAD_FN(Vcall_001ba400_1, GT_LOAD_P(Vtable_001ba400_object2, object2->ptr_0)->ptr_8)(object2, &frame.slot_2c, gt_ptr_from_u32(*((u32 *) (((void *) object2) + 0x0))), fvalue3);
  aux_ptr = (void *) (GT_LOAD_P(u8, frame.slot_28) + (-0xc));
  GT_STORE_P(frame.slot_2c , gen_tbl_004c9990);
  if ((aux_ptr != gen_arru32_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_28) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(aux_ptr, &frame.slot_30);
  }
  value->u32_60 = (value->u32_60 & 0xfffffff7) | ((frame.slot_2f[0] & 1) << 3);
  return;
}
