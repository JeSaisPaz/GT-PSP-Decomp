/* GT PSP EBOOT 0x001bd7b4 - leaf helper */
#include "g2x_extra.h"
void fn_str_mmoveactor_001bd7b4(s32 value, s32 value2)
{
  Frame_001bd7b4 frame;
  if ((value == 1) && (value2 == 0xffff))
  {
    FUN_0028e114(gen_arru32_004f0d90, gen_str_004a20e4, 0xe0, gen_code_001bd6fc, gen_code_001befa0, gen_code_001bd720);
    FUN_00179534(gen_arru32_004f0d80, gen_str_004a20e4, gt_u32_from_ptr((const void *) gen_func_001bf0d0), gt_u32_from_ptr((const void *) gen_func_001bece8));
    GT_STORE_P(frame.slot_18 , (void *) GT_LOAD_P(void, gen_ptr_00488b54));
    frame.slot_14 = gen_data_00488b58;
    FUN_003fbde4(gen_arru32_004f0e1c, gen_str_004a20f0, &frame.slot_18, gen_arru8_004f0d80);
    GT_STORE_P(frame.slot_20 , (void *) GT_LOAD_P(void, gen_ptr_00488b4c));
    frame.slot_1c = gen_data_00488b50;
    FUN_003fbde4(gen_arru32_004f0e0c, gen_str_004a20f8, &frame.slot_20, gen_arru8_004f0d80);
    GT_STORE_P(frame.slot_28 , (void *) GT_LOAD_P(void, gen_ptr_00488b44));
    frame.slot_24 = gen_data_00488b48;
    FUN_003fbde4(gen_arru32_004f0dfc, gen_str_004a2104, &frame.slot_28, gen_arru8_004f0d80);
    GT_STORE_P(frame.slot_30 , (void *) GT_LOAD_P(void, gen_ptr_00488b3c));
    frame.slot_2c = gen_data_00488b40;
    FUN_003fbde4(gen_arru32_004f0dec, gen_str_004a2114, &frame.slot_30, gen_arru8_004f0d80);
    GT_STORE_P(frame.slot_38 , (void *) GT_LOAD_P(void, gen_ptr_00488b34));
    frame.slot_34 = gen_data_00488b38;
    FUN_003fbde4(gen_arru32_004f0ddc, gen_arru8_004a211c, &frame.slot_38, gen_arru8_004f0d80);
    GT_STORE_P(frame.slot_40 , (void *) GT_LOAD_P(void, gen_ptr_00488b2c));
    frame.slot_3c = gen_data_00488b30;
    FUN_003fbde4(gen_arru32_004f0dcc, gen_str_004a2120, &frame.slot_40, gen_arru8_004f0d80);
    GT_STORE_P(frame.slot_48 , (void *) GT_LOAD_P(void, gen_ptr_00488b24));
    frame.slot_44 = gen_data_00488b28;
    FUN_003fbde4(gen_arru32_004f0dbc, gen_str_004a2128, &frame.slot_48, gen_arru8_004f0d80);
    GT_STORE_P(frame.slot_50 , (void *) GT_LOAD_P(void, gen_ptr_00488b1c));
    frame.slot_4c = gen_data_00488b20;
    FUN_003fbde4(gen_arru32_004f0dac, gen_arru8_004a2130, &frame.slot_50, gen_arru8_004f0d80);
  }
  return;
}
