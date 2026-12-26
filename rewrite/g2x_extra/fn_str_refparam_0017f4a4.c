/* GT PSP EBOOT 0x0017f4a4 - leaf helper */
#include "g2x_extra.h"
void fn_str_refparam_0017f4a4(s32 value, s32 value2)
{
  Frame_0017f4a4 frame;
  if ((value == 1) && (value2 == 0xffff))
  {
    FUN_00179534(gen_arru32_004f0128, gen_str_0049f6d0, gt_u32_from_ptr((const void *) gen_func_0018047c), gt_u32_from_ptr((const void *) gen_func_00180314));
    GT_STORE_P(frame.slot_20 , (void *) GT_LOAD_P(void, gen_ptr_00488050));
    frame.slot_1c = gen_data_00488054;
    FUN_003eb04c(gen_arru32_004f02bc, gen_str_0049f6e0, &frame.slot_20, gen_arru8_004f0128);
    GT_STORE_P(frame.slot_28 , (void *) GT_LOAD_P(void, gen_ptr_00488048));
    frame.slot_24 = gen_data_0048804c;
    FUN_003eb04c(gen_arru32_004f02ac, gen_arru8_0049f6ec, &frame.slot_28, gen_arru8_004f0128);
    GT_STORE_P(frame.slot_30 , (void *) GT_LOAD_P(void, gen_ptr_00488040));
    frame.slot_2c = gen_data_00488044;
    FUN_003eb04c(gen_arru32_004f029c, gen_str_0049f6f4, &frame.slot_30, gen_arru8_004f0128);
    GT_STORE_P(frame.slot_38 , (void *) GT_LOAD_P(void, gen_ptr_00488038));
    frame.slot_34 = gen_data_0048803c;
    FUN_003eb04c(gen_arru32_004f028c, gen_str_0049f700, &frame.slot_38, gen_arru8_004f0128);
    GT_STORE_P(frame.slot_40 , (void *) GT_LOAD_P(void, gen_ptr_00488030));
    frame.slot_3c = gen_data_00488034;
    FUN_003eb04c(gen_arru32_004f027c, gen_str_0049f70c, &frame.slot_40, gen_arru8_004f0128);
    GT_STORE_P(frame.slot_48 , (void *) GT_LOAD_P(void, gen_ptr_00488028));
    frame.slot_44 = gen_data_0048802c;
    FUN_003eb04c(gen_arru32_004f026c, gen_str_0049f718, &frame.slot_48, gen_arru8_004f0128);
    GT_STORE_P(frame.slot_50 , (void *) GT_LOAD_P(void, gen_ptr_00488020));
    frame.slot_4c = gen_data_00488024;
    FUN_003eb04c(gen_arru32_004f025c, gen_str_0049f720, &frame.slot_50, gen_arru8_004f0128);
    GT_STORE_P(frame.slot_58 , (void *) GT_LOAD_P(void, gen_ptr_00488018));
    frame.slot_54 = gen_data_0048801c;
    FUN_003eb04c(gen_arru32_004f024c, gen_str_0049f730, &frame.slot_58, gen_arru8_004f0128);
    GT_STORE_P(frame.slot_60 , (void *) GT_LOAD_P(void, gen_ptr_00488010));
    frame.slot_5c = gen_data_00488014;
    FUN_003eb04c(gen_arru32_004f023c, gen_arru8_0049f738, &frame.slot_60, gen_arru8_004f0128);
    GT_STORE_P(frame.slot_68 , (void *) GT_LOAD_P(void, gen_ptr_00488008));
    frame.slot_64 = gen_data_0048800c;
    FUN_003eb04c(gen_arru32_004f022c, gen_str_0049f740, &frame.slot_68, gen_arru8_004f0128);
    GT_STORE_P(frame.slot_70 , (void *) GT_LOAD_P(void, gen_ptr_00488000));
    frame.slot_6c = gen_data_00488004;
    FUN_003eb04c(gen_arru32_004f021c, gen_str_0049f748, &frame.slot_70, gen_arru8_004f0128);
    GT_STORE_P(frame.slot_78 , (void *) GT_LOAD_P(void, gen_ptr_00487ff8));
    frame.slot_74 = gen_data_00487ffc;
    FUN_003eb04c(gen_arru32_004f020c, gen_str_0049f750, &frame.slot_78, gen_arru8_004f0128);
    GT_STORE_P(frame.slot_80 , (void *) GT_LOAD_P(void, gen_ptr_00487ff0));
    frame.slot_7c = gen_data_00487ff4;
    FUN_003eb04c(gen_arru32_004f01fc, gen_str_0049f758, &frame.slot_80, gen_arru8_004f0128);
    GT_STORE_P(frame.slot_88 , (void *) GT_LOAD_P(void, gen_ptr_00487fe8));
    frame.slot_84 = gen_data_00487fec;
    FUN_003eb04c(gen_arru32_004f01ec, gen_str_0049f768, &frame.slot_88, gen_arru8_004f0128);
    GT_STORE_P(frame.slot_90 , (void *) GT_LOAD_P(void, gen_ptr_00487fe0));
    frame.slot_8c = gen_data_00487fe4;
    FUN_003eb04c(gen_arru32_004f01dc, gen_str_0049f778, &frame.slot_90, gen_arru8_004f0128);
    GT_STORE_P(frame.slot_98 , (void *) GT_LOAD_P(void, gen_ptr_00487fd8));
    frame.slot_94 = gen_data_00487fdc;
    FUN_003eb04c(gen_arru32_004f01cc, gen_str_0049f788, &frame.slot_98, gen_arru8_004f0128);
    GT_STORE_P(frame.slot_a0 , (void *) GT_LOAD_P(void, gen_ptr_00487fd0));
    frame.slot_9c = gen_data_00487fd4;
    FUN_003eb04c(gen_arru32_004f01bc, gen_str_0049f798, &frame.slot_a0, gen_arru8_004f0128);
    GT_STORE_P(frame.slot_a8 , (void *) GT_LOAD_P(void, gen_ptr_00487fc8));
    frame.slot_a4 = gen_data_00487fcc;
    FUN_003eb04c(gen_arru32_004f01ac, gen_str_0049f7a8, &frame.slot_a8, gen_arru8_004f0128);
    GT_STORE_P(frame.slot_b0 , (void *) GT_LOAD_P(void, gen_ptr_00487fc0));
    frame.slot_ac = gen_data_00487fc4;
    FUN_003eb04c(gen_arru32_004f019c, gen_str_0049f7b8, &frame.slot_b0, gen_arru8_004f0128);
    GT_STORE_P(frame.slot_b8 , (void *) GT_LOAD_P(void, gen_ptr_00487fb8));
    frame.slot_b4 = gen_data_00487fbc;
    FUN_003eb04c(gen_arru32_004f018c, gen_str_0049f7c8, &frame.slot_b8, gen_arru8_004f0128);
    GT_STORE_P(frame.slot_c0 , (void *) GT_LOAD_P(void, gen_ptr_00487fb0));
    frame.slot_bc = gen_data_00487fb4;
    FUN_003eb04c(gen_arru32_004f017c, gen_str_0049f7dc, &frame.slot_c0, gen_arru8_004f0128);
    GT_STORE_P(frame.slot_c8 , (void *) GT_LOAD_P(void, gen_ptr_00487fa8));
    frame.slot_c4 = gen_data_00487fac;
    FUN_003eb04c(gen_arru32_004f016c, gen_str_0049f7f0, &frame.slot_c8, gen_arru8_004f0128);
    GT_STORE_P(frame.slot_d0 , (void *) GT_LOAD_P(void, gen_ptr_00487fa0));
    frame.slot_cc = gen_data_00487fa4;
    FUN_003eb04c(gen_arru32_004f015c, gen_str_0049f7f8, &frame.slot_d0, gen_arru8_004f0128);
    GT_STORE_P(frame.slot_d8 , (void *) GT_LOAD_P(void, gen_ptr_00487f98));
    frame.slot_d4 = gen_data_00487f9c;
    FUN_003eb04c(gen_arru32_004f014c, gen_str_0049f804, &frame.slot_d8, gen_arru8_004f0128);
    GT_STORE_P(frame.slot_e0 , (void *) GT_LOAD_P(void, gen_ptr_00487f90));
    frame.slot_dc = gen_data_00487f94;
    FUN_003eb04c(gen_arru32_004f013c, gen_str_0049f80c, &frame.slot_e0, gen_arru8_004f0128);
  }
  return;
}
