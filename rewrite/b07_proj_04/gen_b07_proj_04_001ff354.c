/* GT PSP EBOOT 0x001ff354 - leaf helper */
#include "b07_proj_04.h"
void gen_b07_proj_04_001ff354(s32 value, Arg1Object_f27c56 *object2, float fvalue3)
{
  Frame_001ff354 frame;
  s32 state;
  u32 *aux_ptr;
  frame.slot_2c = 0xffffffff;
  GT_STORE_P(frame.slot_30 , gen_arru8_00570fdc);
  GT_STORE_P(frame.slot_38 , gen_arru8_00570fdc);
  GT_STORE_P(frame.slot_34 , gen_tbl_004c99d8);
  GT_STORE_P(frame.slot_28 , &frame.slot_38);
  GT_LOAD_FN(Vcall_001ff354_1, GT_LOAD_P(Vtable_001ff354_object2, object2->ptr_0)->ptr_8)(object2, &frame.slot_34, gt_ptr_from_u32(*((u32 *) (((void *) object2) + 0x0))), fvalue3);
  aux_ptr = (void *) (GT_LOAD_P(u8, frame.slot_30) + (-0xc));
  GT_STORE_P(frame.slot_34 , gen_tbl_004c9990);
  if (aux_ptr != gen_arru32_00570fd0)
  {
    state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_30) + (-4), 0xffffffff);
    if (state < 1)
    {
      FUN_0038142c(aux_ptr, frame.slot_3e);
    }
  }
  FUN_001e8f44(&frame.slot_3c, object2, &frame.slot_38);
  FUN_650c_003815e0(value + 0x104, &frame.slot_3c);
  if ((GT_LOAD_P(u8, frame.slot_3c) + (-0xc)) != gen_arru8_00570fd0)
  {
    state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_3c) + (-4), 0xffffffff);
    if (state < 1)
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_3c) + (-0xc), &frame.slot_3f);
    }
  }
  aux_ptr = (void *) (GT_LOAD_P(u8, frame.slot_38) + (-0xc));
  if ((aux_ptr != gen_arru32_00570fd0) && ((state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_38) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(aux_ptr, &frame.slot_40);
  }
  return;
}
