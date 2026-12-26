/* GT PSP EBOOT 0x001c67b0 - leaf helper */
#include "b07_proj_r2_00.h"
void fn_str_h_spacing_001c67b0(s32 value, s32 value2)
{
  Frame_001c67b0 frame;
  if ((value == 1) && (value2 == 0xffff))
  {
    FUN_0306_0028e114(gen_arru32_004f0ed0, gen_str_004a26a0, 0x170, gen_code_001c66d4, gen_code_001c6f80, gen_code_001c66f8);
    FUN_00179534(gen_arru32_004f0ec0, gen_str_004a26a0, gt_u32_from_ptr((const void *)gen_func_001c7144), gt_u32_from_ptr((const void *)gen_func_001c7100));
    GT_STORE_P(frame.slot_20 , (u8 *) GT_LOAD_P(void, gen_ptr_00488cb8));
    frame.slot_1c = gen_data_00488cbc;
    FUN_003fddc0(gen_arru32_004f0f2c, gen_str_004a26a8, &frame.slot_20, gen_arru8_004f0ec0);
    GT_STORE_P(frame.slot_28 , (u8 *) GT_LOAD_P(void, gen_ptr_00488cb0));
    frame.slot_24 = gen_data_00488cb4;
    FUN_003fddc0(gen_arru32_004f0f1c, gen_str_004a26b0, &frame.slot_28, gen_arru8_004f0ec0);
    GT_STORE_P(frame.slot_30 , (u8 *) GT_LOAD_P(void, gen_ptr_00488ca8));
    frame.slot_2c = gen_data_00488cac;
    FUN_003fddc0(gen_arru32_004f0f0c, gen_str_004a26bc, &frame.slot_30, gen_arru8_004f0ec0);
    GT_STORE_P(frame.slot_38 , (u8 *) GT_LOAD_P(void, gen_ptr_00488ca0));
    frame.slot_34 = gen_data_00488ca4;
    FUN_003fddc0(gen_arru32_004f0efc, gen_str_004a26cc, &frame.slot_38, gen_arru8_004f0ec0);
    GT_STORE_P(frame.slot_40 , (u8 *) GT_LOAD_P(void, gen_ptr_00488c98));
    frame.slot_3c = gen_data_00488c9c;
    FUN_003fddc0(gen_arru32_004f0eec, gen_str_004a26d8, &frame.slot_40, gen_arru8_004f0ec0);
  }
  return;
}
