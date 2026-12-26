/* GT PSP EBOOT 0x001819b8 - leaf helper */
#include "p2_b06_00.h"
void gen_p2_b06_00_001819b8(Arg0Object_a3be79 *value, Arg1Object_e909b8 *object2, float fvalue3)
{
  Frame_001819b8 frame;
  s32 state;
  u32 *aux_ptr;
  frame.slot_30 = 0xffffffff;
  GT_STORE_P(frame.slot_34 , gen_arru8_00570fdc);
  GT_STORE_P(frame.slot_3c , gen_arru8_00570fdc);
  GT_STORE_P(frame.slot_38 , gen_tbl_004c99d8);
  GT_STORE_P(frame.slot_2c , &frame.slot_3c);
  GT_LOAD_FN(Vcall_001819b8_1, GT_LOAD_P(Vtable_001819b8_object2, object2->ptr_0)->ptr_8)(object2, &frame.slot_38, gt_ptr_from_u32(*((u32 *) (((void *) object2) + 0x0))), fvalue3);
  aux_ptr = (void *) (GT_LOAD_P(u8, frame.slot_34) + (-0xc));
  GT_STORE_P(frame.slot_38 , gen_tbl_004c9990);
  if (aux_ptr != gen_arru32_00570fd0)
  {
    state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_34) + (-4), 0xffffffff);
    if (state < 1)
    {
      FUN_0038142c(aux_ptr, frame.slot_3f);
    }
  }
  FUN_6c6e_003815e0(((void *) value) + 0x30, &frame.slot_3c);
  aux_ptr = (void *) (GT_LOAD_P(u8, frame.slot_3c) + (-0xc));
  value->u8_c4 = 1;
  if ((aux_ptr != gen_arru32_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_3c) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(aux_ptr, &frame.slot_40);
  }
  return;
}
