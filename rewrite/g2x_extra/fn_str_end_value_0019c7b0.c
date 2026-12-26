/* GT PSP EBOOT 0x0019c7b0 - leaf helper */
#include "g2x_extra.h"
void fn_str_end_value_0019c7b0(s32 value, s32 value2)
{
  Frame_0019c7b0 frame;
  if ((value == 1) && (value2 == 0xffff))
  {
    FUN_0028e114(gen_arru32_004f07b4, gen_str_004a0a48, 0xb8, gen_code_0019c6e0, gen_code_0019dcc4, gen_code_0019c704);
    FUN_00179534(gen_arru32_004f07a4, gen_str_004a0a48, gt_u32_from_ptr((const void *) gen_func_0019d6ac), gt_u32_from_ptr((const void *) gen_func_0019d668));
    GT_STORE_P(frame.slot_30 , (void *) GT_LOAD_P(void, gen_ptr_00488510));
    frame.slot_2c = gen_data_00488514;
    FUN_003f06ac(gen_arru32_004f0810, gen_str_004a0a5c, &frame.slot_30, gen_arru8_004f07a4);
    GT_STORE_P(frame.slot_38 , (void *) GT_LOAD_P(void, gen_ptr_00488508));
    frame.slot_34 = gen_data_0048850c;
    FUN_003f06ac(gen_arru32_004f0800, gen_str_004a0a68, &frame.slot_38, gen_arru8_004f07a4);
    GT_STORE_P(frame.slot_40 , (void *) GT_LOAD_P(void, gen_ptr_00488500));
    frame.slot_3c = gen_data_00488504;
    FUN_003f06ac(gen_arru32_004f07f0, gen_str_004a0a74, &frame.slot_40, gen_arru8_004f07a4);
    FUN_00179534(gen_arru32_004f0794, gen_str_004a0a7c, gt_u32_from_ptr((const void *) gen_func_0019d608), gt_u32_from_ptr((const void *) gen_func_0019d5c4));
    GT_STORE_P(frame.slot_48 , (void *) GT_LOAD_P(void, gen_ptr_004884f8));
    frame.slot_44 = gen_data_004884fc;
    FUN_003f06e4(gen_arru32_004f07e0, gen_str_004a0a5c, &frame.slot_48, gen_arru8_004f0794);
    GT_STORE_P(frame.slot_50 , (void *) GT_LOAD_P(void, gen_ptr_004884f0));
    frame.slot_4c = gen_data_004884f4;
    FUN_003f06e4(gen_arru32_004f07d0, gen_str_004a0a68, &frame.slot_50, gen_arru8_004f0794);
  }
  return;
}
