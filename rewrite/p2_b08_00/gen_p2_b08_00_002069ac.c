/* GT PSP EBOOT 0x002069ac - leaf helper */
#include "p2_b08_00.h"
void gen_p2_b08_00_002069ac(s32 value, Arg1Object_c9a7ae *object2, float fvalue3)
{
  Frame_002069ac frame;
  s32 state;
  u32 *aux_ptr;
  frame.slot_20 = value + 0x10c;
  GT_STORE_P(frame.slot_28 , gen_arru8_00570fdc);
  frame.slot_24 = 0xffffffff;
  GT_STORE_P(frame.slot_2c , gen_tbl_004cbcb0);
  GT_LOAD_FN(Vcall_002069ac_1, GT_LOAD_P(Vtable_002069ac_object2, object2->ptr_0)->ptr_8)(object2, &frame.slot_2c, ((void *) gt_ptr_from_u32(value)) + 0x10c, gt_ptr_from_u32(*((u32 *) (((void *) object2) + 0x0))), fvalue3);
  aux_ptr = (void *) (GT_LOAD_P(u8, frame.slot_28) + (-0xc));
  GT_STORE_P(frame.slot_2c , gen_tbl_004c9990);
  if ((aux_ptr != gen_arru32_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_28) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(aux_ptr, frame.slot_30);
  }
  FUN_00202ed8(value);
  return;
}
