/* GT PSP EBOOT 0x001d44e8 - leaf helper */
#include "b07_proj_r2_01.h"
void fn_str_end_delay_001d44e8(s32 value, s32 value2)
{
  Frame_001d44e8 frame;
  if ((value == 1) && (value2 == 0xffff))
  {
    FUN_0306_0028e114(gen_arru32_004f1280, gen_str_004a31c8, 0xa8, gen_code_001d4388, gen_code_001d55c4, gen_code_001d43ac);
    FUN_00179534(gen_arru32_004f1270, gen_str_004a31c8, gt_u32_from_ptr((const void *)gen_func_001d5060), gt_u32_from_ptr((const void *)gen_func_001d4ef8));
    GT_STORE_P(frame.slot_20 , (u8 *) GT_LOAD_P(void, gen_ptr_004891c8));
    frame.slot_1c = gen_data_004891cc;
    FUN_004005a0(gen_arru32_004f12fc, gen_str_004a31d8, &frame.slot_20, gen_arru8_004f1270);
    GT_STORE_P(frame.slot_28 , (u8 *) GT_LOAD_P(void, gen_ptr_004891c0));
    frame.slot_24 = gen_data_004891c4;
    FUN_004005a0(gen_arru32_004f12ec, gen_str_004a31e8, &frame.slot_28, gen_arru8_004f1270);
    GT_STORE_P(frame.slot_30 , (u8 *) GT_LOAD_P(void, gen_ptr_004891b8));
    frame.slot_2c = gen_data_004891bc;
    FUN_004005a0(gen_arru32_004f12dc, gen_str_004a31fc, &frame.slot_30, gen_arru8_004f1270);
    GT_STORE_P(frame.slot_38 , (u8 *) GT_LOAD_P(void, gen_ptr_004891b0));
    frame.slot_34 = gen_data_004891b4;
    FUN_004005a0(gen_arru32_004f12cc, gen_str_004a3208, &frame.slot_38, gen_arru8_004f1270);
    GT_STORE_P(frame.slot_40 , (u8 *) GT_LOAD_P(void, gen_ptr_004891a8));
    frame.slot_3c = gen_data_004891ac;
    FUN_004005a0(gen_arru32_004f12bc, gen_str_004a3214, &frame.slot_40, gen_arru8_004f1270);
    GT_STORE_P(frame.slot_48 , (u8 *) GT_LOAD_P(void, gen_ptr_004891a0));
    frame.slot_44 = gen_data_004891a4;
    FUN_004005a0(gen_arru32_004f12ac, gen_str_004a3220, &frame.slot_48, gen_arru8_004f1270);
    GT_STORE_P(frame.slot_50 , (u8 *) GT_LOAD_P(void, gen_ptr_00489198));
    frame.slot_4c = gen_data_0048919c;
    FUN_004005a0(gen_arru32_004f129c, gen_str_004a3228, &frame.slot_50, gen_arru8_004f1270);
  }
  return;
}
