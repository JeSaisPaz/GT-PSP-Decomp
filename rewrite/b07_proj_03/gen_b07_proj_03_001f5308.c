/* GT PSP EBOOT 0x001f5308 - leaf helper */
#include "b07_proj_03.h"
void gen_b07_proj_03_001f5308(void *value, Arg1Object_befb43 *object2)
{
  Frame_001f5308 frame;
  s32 state;
  u32 *aux_ptr;
  FUN_001f609c(frame.slot_4c);
  GT_STORE_P(frame.slot_38 , gen_arru8_00570fdc);
  frame.slot_34 = 0xffffffff;
  GT_STORE_P(frame.slot_3c , gen_tbl_004cbcb0);
  GT_STORE_P(frame.slot_30 , frame.slot_4c);
  GT_LOAD_FN(Vcall_001f5308_1, GT_LOAD_P(Vtable_001f5308_object2, object2->ptr_0)->ptr_8)(object2, &frame.slot_3c, gt_ptr_from_u32(*((u32 *) (((void *) object2) + 0x0))));
  aux_ptr = (void *) (GT_LOAD_P(u8, frame.slot_38) + (-0xc));
  GT_STORE_P(frame.slot_3c , gen_tbl_004c9990);
  if ((aux_ptr != gen_arru32_00570fd0) && ((state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_38) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(aux_ptr, frame.slot_50);
  }
  FUN_b3b3_001f3bd4(value, frame.slot_4c);
  FUN_001f5b74(frame.slot_4c);
  return;
}
