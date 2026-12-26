/* GT PSP EBOOT 0x001b50b4 - leaf helper */
#include "p2_b06_00.h"
void gen_p2_b06_00_001b50b4(Arg0Object_3c672d *value, Arg1Object_6ee963 *object2)
{
  Frame_001b50b4 frame;
  s32 state;
  u32 *aux_ptr;
  u32 result;
  FUN_001b4ba0(GT_LOAD_P(LocalView_p2_b06_00_NestedView_001b50b4_1, value->ptr_c));
  if (value->s32_8 < 0)
  {
    result = GT_LOAD_P(LocalView_p2_b06_00_NestedView_001b50b4_1, value->ptr_c)->u32_c;
    FUN_001b6c14(&frame.slot_4c);
    GT_STORE_P(frame.slot_44 , gen_arru8_00570fdc);
    frame.slot_40 = 0xffffffff;
    GT_STORE_P(frame.slot_48 , gen_tbl_004cad90);
    GT_STORE_P(frame.slot_3c , &frame.slot_4c);
    fn_str_mwidget_002149c0(&frame.slot_48, object2);
    FUN_fix127600_001b4c6c(GT_LOAD_P(LocalView_p2_b06_00_NestedView_001b50b4_1, value->ptr_c), frame.slot_4c, result);
    GT_STORE_P(frame.slot_48 , gen_tbl_004c9990);
    aux_ptr = (void *) (GT_LOAD_P(u8, frame.slot_44) + (-0xc));
    if ((aux_ptr != gen_arru32_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_44) + (-4), 0xffffffff), state < 1)))
    {
      FUN_0038142c(aux_ptr, frame.slot_4f);
    }
    FUN_4202_002579ec(&frame.slot_4c);
  }
  else
  {
    result = GT_LOAD_P(LocalView_p2_b06_00_NestedView_001b50b4_1, value->ptr_c)->u32_c;
    while (1)
    {
      FUN_001b6c14(&frame.slot_4c);
      GT_STORE_P(frame.slot_44 , gen_arru8_00570fdc);
      frame.slot_40 = 0xffffffff;
      GT_STORE_P(frame.slot_48 , gen_tbl_004cad90);
      GT_STORE_P(frame.slot_3c , &frame.slot_4c);
      GT_LOAD_FN(Vcall_001b50b4_1, GT_LOAD_P(Vtable_001b50b4_object2, object2->ptr_0)->ptr_8)(object2, &frame.slot_48);
      aux_ptr = (void *) (GT_LOAD_P(u8, frame.slot_44) + (-0xc));
      GT_STORE_P(frame.slot_48 , gen_tbl_004c9990);
      if ((aux_ptr != gen_arru32_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_44) + (-4), 0xffffffff), state < 1)))
      {
        FUN_0038142c(aux_ptr, &frame.slot_50);
      }
      if (object2->s32_34 == 0x103)
        break;
      if (frame.slot_4c != 0)
      {
        FUN_70d5_001b4c6c(GT_LOAD_P(LocalView_p2_b06_00_NestedView_001b50b4_1, value->ptr_c), frame.slot_4c, gt_ptr_from_u32(result));
      }
      FUN_4202_002579ec(&frame.slot_4c);
    }

    FUN_4202_002579ec(&frame.slot_4c);
    FUN_8cdc_001e8958(object2, 0x7d);
  }
  return;
}
