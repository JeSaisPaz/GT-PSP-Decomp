/* GT PSP EBOOT 0x00209214 - leaf helper */
#include "p2_b08_00.h"
void fn_str_pad_left_00209214(s32 value, s32 value2)
{
  Frame_00209214 frame;
  if ((value == 1) && (value2 == 0xffff))
  {
    FUN_0028e114(gen_arru32_004f2044, gen_arru8_004a548c, 0x120, gen_code_00208f94, gen_code_00209f10, gen_code_00208fb8);
    FUN_37d6_00179534(gen_arru32_004f2034, gen_arru8_004a548c, gt_u32_from_ptr((const void *)gen_func_0020a0d4), gt_u32_from_ptr((const void *)gen_func_0020a090));
    GT_STORE_P(frame.slot_18 , (u8 *) GT_LOAD_P(void, gen_ptr_00489fe8));
    frame.slot_14 = gen_data_00489fec;
    FUN_00410738(gen_arru32_004f20f0, gen_str_004a5494, &frame.slot_18, gen_arru8_004f2034);
    GT_STORE_P(frame.slot_20 , (u8 *) GT_LOAD_P(void, gen_ptr_00489fe0));
    frame.slot_1c = gen_data_00489fe4;
    FUN_00410738(gen_arru32_004f20e0, gen_str_004a54a4, &frame.slot_20, gen_arru8_004f2034);
    GT_STORE_P(frame.slot_28 , (u8 *) GT_LOAD_P(void, gen_ptr_00489fd8));
    frame.slot_24 = gen_data_00489fdc;
    FUN_00410738(gen_arru32_004f20d0, gen_str_004a54b4, &frame.slot_28, gen_arru8_004f2034);
    GT_STORE_P(frame.slot_30 , (u8 *) GT_LOAD_P(void, gen_ptr_00489fd0));
    frame.slot_2c = gen_data_00489fd4;
    FUN_00410738(gen_arru32_004f20c0, gen_str_004a54c4, &frame.slot_30, gen_arru8_004f2034);
    GT_STORE_P(frame.slot_38 , (u8 *) GT_LOAD_P(void, gen_ptr_00489fc8));
    frame.slot_34 = gen_data_00489fcc;
    FUN_00410738(gen_arru32_004f20b0, gen_str_004a54d8, &frame.slot_38, gen_arru8_004f2034);
    GT_STORE_P(frame.slot_40 , (u8 *) GT_LOAD_P(void, gen_ptr_00489fc0));
    frame.slot_3c = gen_data_00489fc4;
    FUN_00410738(gen_arru32_004f20a0, gen_str_004a54e4, &frame.slot_40, gen_arru8_004f2034);
    GT_STORE_P(frame.slot_48 , (u8 *) GT_LOAD_P(void, gen_ptr_00489fb8));
    frame.slot_44 = gen_data_00489fbc;
    FUN_00410738(gen_arru32_004f2090, gen_str_004a54f0, &frame.slot_48, gen_arru8_004f2034);
    GT_STORE_P(frame.slot_50 , (u8 *) GT_LOAD_P(void, gen_ptr_00489fb0));
    frame.slot_4c = gen_data_00489fb4;
    FUN_00410738(gen_arru32_004f2080, gen_str_004a54f8, &frame.slot_50, gen_arru8_004f2034);
    GT_STORE_P(frame.slot_58 , (u8 *) GT_LOAD_P(void, gen_ptr_00489fa8));
    frame.slot_54 = gen_data_00489fac;
    FUN_00410738(gen_arru32_004f2070, gen_str_004a5504, &frame.slot_58, gen_arru8_004f2034);
    GT_STORE_P(frame.slot_60 , (u8 *) GT_LOAD_P(void, gen_ptr_00489fa0));
    frame.slot_5c = gen_data_00489fa4;
    FUN_00410738(gen_arru32_004f2060, gen_str_004a5514, &frame.slot_60, gen_arru8_004f2034);
  }
  return;
}
