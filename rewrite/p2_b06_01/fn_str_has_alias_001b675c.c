/* GT PSP EBOOT 0x001b675c - leaf helper */
#include "p2_b06_01.h"
void fn_str_has_alias_001b675c(s32 value, s32 value2)
{
  Frame_001b675c frame;
  if ((value == 1) && (value2 == 0xffff))
  {
    FUN_0028e114(gen_arru32_004f0cd0, gen_str_004a1c28, 100, gen_code_001b63f0, gen_code_001ba7e4, gen_code_001b6414);
    FUN_37d6_00179534(gen_arru32_004f0cc0, gen_str_004a1c28, gt_u32_from_ptr((const void *)gen_func_001b8e00), gt_u32_from_ptr((const void *)gen_func_001b8c98));
    GT_STORE_P(frame.slot_18 , (u8 *) GT_LOAD_P(void, gen_ptr_00488a30));
    frame.slot_14 = gen_data_00488a34;
    FUN_003fa6e0(gen_arru32_004f0d3c, gen_arru8_004a1c30, &frame.slot_18, gen_arru8_004f0cc0);
    GT_STORE_P(frame.slot_20 , (u8 *) GT_LOAD_P(void, gen_ptr_00488a28));
    frame.slot_1c = gen_data_00488a2c;
    FUN_003fa6e0(gen_arru32_004f0d2c, gen_str_004a1c38, &frame.slot_20, gen_arru8_004f0cc0);
    GT_STORE_P(frame.slot_28 , (u8 *) GT_LOAD_P(void, gen_ptr_00488a20));
    frame.slot_24 = gen_data_00488a24;
    FUN_003fa6e0(gen_arru32_004f0d1c, gen_str_004a1c44, &frame.slot_28, gen_arru8_004f0cc0);
    GT_STORE_P(frame.slot_30 , (u8 *) GT_LOAD_P(void, gen_ptr_00488a18));
    frame.slot_2c = gen_data_00488a1c;
    FUN_003fa6e0(gen_arru32_004f0d0c, gen_str_004a1c50, &frame.slot_30, gen_arru8_004f0cc0);
    GT_STORE_P(frame.slot_38 , (u8 *) GT_LOAD_P(void, gen_ptr_00488a10));
    frame.slot_34 = gen_data_00488a14;
    FUN_003fa6e0(gen_arru32_004f0cfc, gen_str_004a1c60, &frame.slot_38, gen_arru8_004f0cc0);
    GT_STORE_P(frame.slot_40 , (u8 *) GT_LOAD_P(void, gen_ptr_00488a08));
    frame.slot_3c = gen_data_00488a0c;
    FUN_003fa6e0(gen_arru32_004f0cec, gen_str_004a1c70, &frame.slot_40, gen_arru8_004f0cc0);
  }
  return;
}
