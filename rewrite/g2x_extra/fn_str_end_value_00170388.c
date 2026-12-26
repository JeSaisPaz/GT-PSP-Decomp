/* GT PSP EBOOT 0x00170388 - leaf helper */
#include "g2x_extra.h"
void fn_str_end_value_00170388(s32 value, s32 value2)
{
  Frame_00170388 frame;
  if ((value == 1) && (value2 == 0xffff))
  {
    FUN_0028e114(gen_arru32_004effa4, gen_str_0049ecac, 0xb8, gen_code_001702b8, gen_code_0017196c, gen_code_001702dc);
    FUN_00179534(gen_arru32_004eff94, gen_str_0049ecac, gt_u32_from_ptr((const void *) gen_func_001712f4), gt_u32_from_ptr((const void *) gen_func_001712b0));
    GT_STORE_P(frame.slot_30 , (void *) GT_LOAD_P(void, gen_ptr_00487d44));
    frame.slot_2c = gen_data_00487d48;
    FUN_003e88cc(gen_arru32_004f0000, gen_str_0049ecc0, &frame.slot_30, gen_arru8_004eff94);
    GT_STORE_P(frame.slot_38 , (void *) GT_LOAD_P(void, gen_ptr_00487d3c));
    frame.slot_34 = gen_data_00487d40;
    FUN_003e88cc(gen_arru32_004efff0, gen_str_0049eccc, &frame.slot_38, gen_arru8_004eff94);
    GT_STORE_P(frame.slot_40 , (void *) GT_LOAD_P(void, gen_ptr_00487d34));
    frame.slot_3c = gen_data_00487d38;
    FUN_003e88cc(gen_arru32_004effe0, gen_str_0049ecd8, &frame.slot_40, gen_arru8_004eff94);
    FUN_00179534(gen_arru32_004eff84, gen_str_0049ece0, gt_u32_from_ptr((const void *) gen_func_00171250), gt_u32_from_ptr((const void *) gen_func_0017120c));
    GT_STORE_P(frame.slot_48 , (void *) GT_LOAD_P(void, gen_ptr_00487d2c));
    frame.slot_44 = gen_data_00487d30;
    FUN_003e8904(gen_arru32_004effd0, gen_str_0049ecc0, &frame.slot_48, gen_arru8_004eff84);
    GT_STORE_P(frame.slot_50 , (void *) GT_LOAD_P(void, gen_ptr_00487d24));
    frame.slot_4c = gen_data_00487d28;
    FUN_003e8904(gen_arru32_004effc0, gen_str_0049eccc, &frame.slot_50, gen_arru8_004eff84);
  }
  return;
}
