/* GT PSP EBOOT 0x0018155c - leaf helper */
#include "p2_b06_00.h"
void gen_p2_b06_00_0018155c(Arg0Object_156289 *value, Arg1Object_cf3e9b *object2, float fvalue3)
{
  Frame_0018155c frame;
  s32 state;
  u32 *aux_ptr;
  GT_STORE_P(frame.slot_58 , gen_arru8_00570fdc);
  frame.slot_40 = 0x3f800000;
  frame.slot_54 = 0xffffffff;
  GT_STORE_P(frame.slot_5c , gen_tbl_004ca190);
  frame.slot_34 = 0x3f800000;
  frame.slot_38 = 0x3f800000;
  frame.slot_3c = 0x3f800000;
  frame.slot_30 = 0xffffffff;
  GT_STORE_P(frame.slot_50 , &frame.slot_40);
  GT_LOAD_FN(Vcall_0018155c_1, GT_LOAD_P(Vtable_0018155c_object2, object2->ptr_0)->ptr_8)(object2, &frame.slot_5c, 0, gt_ptr_from_u32(*((u32 *) (((void *) object2) + 0x0))), fvalue3);
  aux_ptr = (void *) (GT_LOAD_P(u8, frame.slot_58) + (-0xc));
  GT_STORE_P(frame.slot_5c , gen_tbl_004c9990);
  if ((aux_ptr != gen_arru32_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_58) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(aux_ptr, frame.slot_60);
  }
  if ((((void *) value) + 0x10) != (&frame.slot_40))
  {
    FUN_3978_001601c4(((void *) value) + 0x10, &frame.slot_40);
    value->u32_20 = frame.slot_30;
  }
  return;
}
