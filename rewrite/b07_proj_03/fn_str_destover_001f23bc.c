/* GT PSP EBOOT 0x001f23bc - leaf helper */
#include "b07_proj_03.h"
void fn_str_destover_001f23bc(s32 value, s32 value2)
{
  Frame_001f23bc frame;
  if ((value == 1) && (value2 == 0xffff))
  {
    FUN_0306_0028e114(gen_arru32_004f19e0, gen_str_004a436c, 0xa0, gen_code_001f20f8, gen_code_001f3534, gen_code_001f211c);
    FUN_00179534(gen_arru32_004f19d0, gen_str_004a436c, gt_u32_from_ptr((const void *)gen_func_001f3098), gt_u32_from_ptr((const void *)gen_func_001f2f30));
    GT_STORE_P(frame.slot_18 , (u8 *) GT_LOAD_P(void, gen_ptr_004899d4));
    frame.slot_14 = gen_data_004899d8;
    FUN_00407584(gen_arru32_004f1a6c, gen_str_004a4378, &frame.slot_18, gen_arru8_004f19d0);
    GT_STORE_P(frame.slot_20 , (u8 *) GT_LOAD_P(void, gen_ptr_004899cc));
    frame.slot_1c = gen_data_004899d0;
    FUN_00407584(gen_arru32_004f1a5c, gen_str_004a4380, &frame.slot_20, gen_arru8_004f19d0);
    GT_STORE_P(frame.slot_28 , (u8 *) GT_LOAD_P(void, gen_ptr_004899c4));
    frame.slot_24 = gen_data_004899c8;
    FUN_00407584(gen_arru32_004f1a4c, gen_str_004a438c, &frame.slot_28, gen_arru8_004f19d0);
    GT_STORE_P(frame.slot_30 , (u8 *) GT_LOAD_P(void, gen_ptr_004899bc));
    frame.slot_2c = gen_data_004899c0;
    FUN_00407584(gen_arru32_004f1a3c, gen_str_004a4398, &frame.slot_30, gen_arru8_004f19d0);
    GT_STORE_P(frame.slot_38 , (u8 *) GT_LOAD_P(void, gen_ptr_004899b4));
    frame.slot_34 = gen_data_004899b8;
    FUN_00407584(gen_arru32_004f1a2c, gen_str_004a43a0, &frame.slot_38, gen_arru8_004f19d0);
    GT_STORE_P(frame.slot_40 , (u8 *) GT_LOAD_P(void, gen_ptr_004899ac));
    frame.slot_3c = gen_data_004899b0;
    FUN_00407584(gen_arru32_004f1a1c, gen_str_004a43a8, &frame.slot_40, gen_arru8_004f19d0);
    GT_STORE_P(frame.slot_48 , (u8 *) GT_LOAD_P(void, gen_ptr_004899a4));
    frame.slot_44 = gen_data_004899a8;
    FUN_00407584(gen_arru32_004f1a0c, gen_arru8_004a43b4, &frame.slot_48, gen_arru8_004f19d0);
    GT_STORE_P(frame.slot_50 , (u8 *) GT_LOAD_P(void, gen_ptr_0048999c));
    frame.slot_4c = gen_data_004899a0;
    FUN_00407584(gen_arru32_004f19fc, gen_str_004a43b8, &frame.slot_50, gen_arru8_004f19d0);
  }
  return;
}
