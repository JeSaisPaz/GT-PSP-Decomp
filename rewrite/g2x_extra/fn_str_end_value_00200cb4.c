/* GT PSP EBOOT 0x00200cb4 - leaf helper */
#include "g2x_extra.h"
void fn_str_end_value_00200cb4(s32 value, s32 value2)
{
  Frame_00200cb4 frame;
  if ((value == 1) && (value2 == 0xffff))
  {
    FUN_8b3a_0028e114(gen_arru32_004f1db4, gen_str_004a4e18, 0xb8, gt_u32_from_ptr((const void *) gen_func_00200be4), gen_code_0020240c, gen_code_00200c08);
    FUN_00179534(gen_arru32_004f1da4, gen_str_004a4e18, gt_u32_from_ptr((const void *) gen_func_00201d1c), gt_u32_from_ptr((const void *) gen_func_00201cd8));
    GT_STORE_P(frame.slot_30 , (void *) GT_LOAD_P(void, gen_ptr_00489d44));
    frame.slot_2c = gen_data_00489d48;
    FUN_0040c998(gen_arru32_004f1e10, gen_str_004a4e2c, &frame.slot_30, gen_arru8_004f1da4);
    GT_STORE_P(frame.slot_38 , (void *) GT_LOAD_P(void, gen_ptr_00489d3c));
    frame.slot_34 = gen_data_00489d40;
    FUN_0040c998(gen_arru32_004f1e00, gen_str_004a4e38, &frame.slot_38, gen_arru8_004f1da4);
    GT_STORE_P(frame.slot_40 , (void *) GT_LOAD_P(void, gen_ptr_00489d34));
    frame.slot_3c = gen_data_00489d38;
    FUN_0040c998(gen_arru32_004f1df0, gen_str_004a4e44, &frame.slot_40, gen_arru8_004f1da4);
    FUN_00179534(gen_arru32_004f1d94, gen_str_004a4e4c, gt_u32_from_ptr((const void *) gen_func_00201c78), gt_u32_from_ptr((const void *) gen_func_00201c34));
    GT_STORE_P(frame.slot_48 , (void *) GT_LOAD_P(void, gen_ptr_00489d2c));
    frame.slot_44 = gen_data_00489d30;
    FUN_0040c9d0(gen_arru32_004f1de0, gen_str_004a4e2c, &frame.slot_48, gen_arru8_004f1d94);
    GT_STORE_P(frame.slot_50 , (void *) GT_LOAD_P(void, gen_ptr_00489d24));
    frame.slot_4c = gen_data_00489d28;
    FUN_0040c9d0(gen_arru32_004f1dd0, gen_str_004a4e38, &frame.slot_50, gen_arru8_004f1d94);
  }
  return;
}
