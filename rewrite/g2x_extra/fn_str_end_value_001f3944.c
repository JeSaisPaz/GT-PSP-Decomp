/* GT PSP EBOOT 0x001f3944 - leaf helper */
#include "g2x_extra.h"
void fn_str_end_value_001f3944(s32 value, s32 value2)
{
  Frame_001f3944 frame;
  if ((value == 1) && (value2 == 0xffff))
  {
    FUN_8b3a_0028e114(gen_arru32_004f1a9c, gen_str_004a44b4, 0xb8, gt_u32_from_ptr((const void *) gen_func_001f386c), gen_code_001f5164, gen_code_001f3890);
    FUN_00179534(gen_arru32_004f1a8c, gen_str_004a44b4, gt_u32_from_ptr((const void *) gen_func_001f4b0c), gt_u32_from_ptr((const void *) gen_func_001f4ac8));
    GT_STORE_P(frame.slot_30 , (void *) GT_LOAD_P(void, gen_ptr_00489a88));
    frame.slot_2c = gen_data_00489a8c;
    FUN_00408330(gen_arru32_004f1af8, gen_str_004a44cc, &frame.slot_30, gen_arru8_004f1a8c);
    GT_STORE_P(frame.slot_38 , (void *) GT_LOAD_P(void, gen_ptr_00489a80));
    frame.slot_34 = gen_data_00489a84;
    FUN_00408330(gen_arru32_004f1ae8, gen_str_004a44d8, &frame.slot_38, gen_arru8_004f1a8c);
    GT_STORE_P(frame.slot_40 , (void *) GT_LOAD_P(void, gen_ptr_00489a78));
    frame.slot_3c = gen_data_00489a7c;
    FUN_00408330(gen_arru32_004f1ad8, gen_str_004a44e4, &frame.slot_40, gen_arru8_004f1a8c);
    FUN_00179534(gen_arru32_004f1a7c, gen_str_004a44ec, gt_u32_from_ptr((const void *) gen_func_001f4a68), gt_u32_from_ptr((const void *) gen_func_001f4a24));
    GT_STORE_P(frame.slot_48 , (void *) GT_LOAD_P(void, gen_ptr_00489a70));
    frame.slot_44 = gen_data_00489a74;
    FUN_00408368(gen_arru32_004f1ac8, gen_str_004a44cc, &frame.slot_48, gen_arru8_004f1a7c);
    GT_STORE_P(frame.slot_50 , (void *) GT_LOAD_P(void, gen_ptr_00489a68));
    frame.slot_4c = gen_data_00489a6c;
    FUN_00408368(gen_arru32_004f1ab8, gen_str_004a44d8, &frame.slot_50, gen_arru8_004f1a7c);
  }
  return;
}
