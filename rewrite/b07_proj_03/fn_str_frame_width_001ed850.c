/* GT PSP EBOOT 0x001ed850 - leaf helper */
#include "b07_proj_03.h"
void fn_str_frame_width_001ed850(s32 value, s32 value2)
{
  Frame_001ed850 frame;
  if ((value == 1) && (value2 == 0xffff))
  {
    FUN_0028e114(gen_arru32_004f18d8, gen_str_004a408c, 0x280, gt_u32_from_ptr((const void *)gen_func_001ed6f4), gen_code_001f0500, gen_code_001ed718);
    FUN_00179534(gen_arru32_004f18c8, gen_str_004a408c, gt_u32_from_ptr((const void *)gen_func_001f06c4), gt_u32_from_ptr((const void *)gen_func_001f0680));
    GT_STORE_P(frame.slot_18 , (u8 *) GT_LOAD_P(void, gen_ptr_00489944));
    frame.slot_14 = gen_data_00489948;
    FUN_0040744c(gen_arru32_004f1984, gen_str_004a409c, &frame.slot_18, gen_arru8_004f18c8);
    GT_STORE_P(frame.slot_20 , (u8 *) GT_LOAD_P(void, gen_ptr_0048993c));
    frame.slot_1c = gen_data_00489940;
    FUN_0040744c(gen_arru32_004f1974, gen_str_004a40ac, &frame.slot_20, gen_arru8_004f18c8);
    GT_STORE_P(frame.slot_28 , (u8 *) GT_LOAD_P(void, gen_ptr_00489934));
    frame.slot_24 = gen_data_00489938;
    FUN_0040744c(gen_arru32_004f1964, gen_str_004a40bc, &frame.slot_28, gen_arru8_004f18c8);
    GT_STORE_P(frame.slot_30 , (u8 *) GT_LOAD_P(void, gen_ptr_0048992c));
    frame.slot_2c = gen_data_00489930;
    FUN_0040744c(gen_arru32_004f1954, gen_str_004a40cc, &frame.slot_30, gen_arru8_004f18c8);
    GT_STORE_P(frame.slot_38 , (u8 *) GT_LOAD_P(void, gen_ptr_00489924));
    frame.slot_34 = gen_data_00489928;
    FUN_0040744c(gen_arru32_004f1944, gen_str_004a40dc, &frame.slot_38, gen_arru8_004f18c8);
    GT_STORE_P(frame.slot_40 , (u8 *) GT_LOAD_P(void, gen_ptr_0048991c));
    frame.slot_3c = gen_data_00489920;
    FUN_0040744c(gen_arru32_004f1934, gen_str_004a40ec, &frame.slot_40, gen_arru8_004f18c8);
    GT_STORE_P(frame.slot_48 , (u8 *) GT_LOAD_P(void, gen_ptr_00489914));
    frame.slot_44 = gen_data_00489918;
    FUN_0040744c(gen_arru32_004f1924, gen_str_004a40fc, &frame.slot_48, gen_arru8_004f18c8);
    GT_STORE_P(frame.slot_50 , (u8 *) GT_LOAD_P(void, gen_ptr_0048990c));
    frame.slot_4c = gen_data_00489910;
    FUN_0040744c(gen_arru32_004f1914, gen_str_004a410c, &frame.slot_50, gen_arru8_004f18c8);
    GT_STORE_P(frame.slot_58 , (u8 *) GT_LOAD_P(void, gen_ptr_00489904));
    frame.slot_54 = gen_data_00489908;
    FUN_0040744c(gen_arru32_004f1904, gen_str_004a411c, &frame.slot_58, gen_arru8_004f18c8);
    GT_STORE_P(frame.slot_60 , (u8 *) GT_LOAD_P(void, gen_ptr_004898fc));
    frame.slot_5c = gen_data_00489900;
    FUN_0040744c(gen_arru32_004f18f4, gen_str_004a4128, &frame.slot_60, gen_arru8_004f18c8);
  }
  return;
}
