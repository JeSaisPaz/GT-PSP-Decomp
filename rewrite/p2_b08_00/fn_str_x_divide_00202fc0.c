/* GT PSP EBOOT 0x00202fc0 - leaf helper */
#include "p2_b08_00.h"
void fn_str_x_divide_00202fc0(s32 value, s32 value2)
{
  Frame_00202fc0 frame;
  if ((value == 1) && (value2 == 0xffff))
  {
    FUN_0031c95c(gen_arru32_004f1f5c, gen_arru8_00489dac, 3);
    FUN_8b3a_0028e114(gen_arru32_004f1e30, gen_str_004a4f54, 0x1b0, gt_u32_from_ptr((const void *)gen_func_00202e20), gen_code_00205268, gen_code_00202e44);
    FUN_37d6_00179534(gen_arru32_004f1e20, gen_str_004a4f54, gt_u32_from_ptr((const void *)gen_func_00205510), gt_u32_from_ptr((const void *)gen_func_00204f38));
    GT_STORE_P(frame.slot_20 , (u8 *) GT_LOAD_P(void, gen_ptr_00489e50));
    frame.slot_1c = gen_data_00489e54;
    FUN_0040e044(gen_arru32_004f1f4c, gen_str_004a4f60, &frame.slot_20, gen_arru8_004f1e20);
    GT_STORE_P(frame.slot_28 , (u8 *) GT_LOAD_P(void, gen_ptr_00489e48));
    frame.slot_24 = gen_data_00489e4c;
    FUN_0040e044(gen_arru32_004f1f3c, gen_str_004a4f70, &frame.slot_28, gen_arru8_004f1e20);
    GT_STORE_P(frame.slot_30 , (u8 *) GT_LOAD_P(void, gen_ptr_00489e40));
    frame.slot_2c = gen_data_00489e44;
    FUN_0040e044(gen_arru32_004f1f2c, gen_str_004a4f7c, &frame.slot_30, gen_arru8_004f1e20);
    GT_STORE_P(frame.slot_38 , (u8 *) GT_LOAD_P(void, gen_ptr_00489e38));
    frame.slot_34 = gen_data_00489e3c;
    FUN_0040e044(gen_arru32_004f1f1c, gen_str_004a4f88, &frame.slot_38, gen_arru8_004f1e20);
    GT_STORE_P(frame.slot_40 , (u8 *) GT_LOAD_P(void, gen_ptr_00489e30));
    frame.slot_3c = gen_data_00489e34;
    FUN_0040e044(gen_arru32_004f1f0c, gen_str_004a4f98, &frame.slot_40, gen_arru8_004f1e20);
    GT_STORE_P(frame.slot_48 , (u8 *) GT_LOAD_P(void, gen_ptr_00489e28));
    frame.slot_44 = gen_data_00489e2c;
    FUN_0040e044(gen_arru32_004f1efc, gen_str_004a4fa0, &frame.slot_48, gen_arru8_004f1e20);
    GT_STORE_P(frame.slot_50 , (u8 *) GT_LOAD_P(void, gen_ptr_00489e20));
    frame.slot_4c = gen_data_00489e24;
    FUN_0040e044(gen_arru32_004f1eec, gen_str_004a4fa8, &frame.slot_50, gen_arru8_004f1e20);
    GT_STORE_P(frame.slot_58 , (u8 *) GT_LOAD_P(void, gen_ptr_00489e18));
    frame.slot_54 = gen_data_00489e1c;
    FUN_0040e044(gen_arru32_004f1edc, gen_str_004a4fb0, &frame.slot_58, gen_arru8_004f1e20);
    GT_STORE_P(frame.slot_60 , (u8 *) GT_LOAD_P(void, gen_ptr_00489e10));
    frame.slot_5c = gen_data_00489e14;
    FUN_0040e044(gen_arru32_004f1ecc, gen_str_004a4fc0, &frame.slot_60, gen_arru8_004f1e20);
    GT_STORE_P(frame.slot_68 , (u8 *) GT_LOAD_P(void, gen_ptr_00489e08));
    frame.slot_64 = gen_data_00489e0c;
    FUN_0040e044(gen_arru32_004f1ebc, gen_str_004a4fd0, &frame.slot_68, gen_arru8_004f1e20);
    GT_STORE_P(frame.slot_70 , (u8 *) GT_LOAD_P(void, gen_ptr_00489e00));
    frame.slot_6c = gen_data_00489e04;
    FUN_0040e044(gen_arru32_004f1eac, gen_str_004a4fe8, &frame.slot_70, gen_arru8_004f1e20);
    GT_STORE_P(frame.slot_78 , (u8 *) GT_LOAD_P(void, gen_ptr_00489df8));
    frame.slot_74 = gen_data_00489dfc;
    FUN_0040e044(gen_arru32_004f1e9c, gen_str_004a5004, &frame.slot_78, gen_arru8_004f1e20);
    GT_STORE_P(frame.slot_80 , (u8 *) GT_LOAD_P(void, gen_ptr_00489df0));
    frame.slot_7c = gen_data_00489df4;
    FUN_0040e044(gen_arru32_004f1e8c, gen_str_004a5014, &frame.slot_80, gen_arru8_004f1e20);
    GT_STORE_P(frame.slot_88 , (u8 *) GT_LOAD_P(void, gen_ptr_00489de8));
    frame.slot_84 = gen_data_00489dec;
    FUN_0040e044(gen_arru32_004f1e7c, gen_str_004a502c, &frame.slot_88, gen_arru8_004f1e20);
    GT_STORE_P(frame.slot_90 , (u8 *) GT_LOAD_P(void, gen_ptr_00489de0));
    frame.slot_8c = gen_data_00489de4;
    FUN_0040e044(gen_arru32_004f1e6c, gen_str_004a5044, &frame.slot_90, gen_arru8_004f1e20);
    GT_STORE_P(frame.slot_98 , (u8 *) GT_LOAD_P(void, gen_ptr_00489dd8));
    frame.slot_94 = gen_data_00489ddc;
    FUN_0040e044(gen_arru32_004f1e5c, gen_str_004a5060, &frame.slot_98, gen_arru8_004f1e20);
    GT_STORE_P(frame.slot_a0 , (u8 *) GT_LOAD_P(void, gen_ptr_00489dd0));
    frame.slot_9c = gen_data_00489dd4;
    FUN_0040e044(gen_arru32_004f1e4c, gen_str_004a5078, &frame.slot_a0, gen_arru8_004f1e20);
  }
  return;
}
