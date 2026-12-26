/* GT PSP EBOOT 0x001c8aa4 - leaf helper */
#include "b07_proj_r2_00.h"
void fn_str_mlistbox_001c8aa4(s32 value, s32 value2)
{
  Frame_001c8aa4 frame;
  if (value == 1)
  {
    if (value2 == 0xffff)
    {
      thunk_FUN_003304b0(gen_arru8_004f1134);
      thunk_FUN_003304b0(gen_arru8_004f110c);
      FUN_0028e114(gen_arru32_004f0f78, gen_str_004a27c0, 0x1d0, gt_u32_from_ptr((const void *)gen_func_001c88a4), gen_code_001cfcb0, gen_code_001c88c8);
      FUN_0031c95c(gen_arru32_004f1104, gen_arru8_00488cc4, 2);
      FUN_00179534(gen_arru32_004f0f68, gen_str_004a27c0, gt_u32_from_ptr((const void *)gen_func_001ccb80), gt_u32_from_ptr((const void *)gen_func_001cc398));
      GT_STORE_P(frame.slot_20 , (u8 *) GT_LOAD_P(void, gen_ptr_00488d90));
      frame.slot_1c = gen_data_00488d94;
      FUN_003fe424(gen_arru32_004f10f4, gen_str_004a27cc, &frame.slot_20, gen_arru8_004f0f68);
      GT_STORE_P(frame.slot_28 , (u8 *) GT_LOAD_P(void, gen_ptr_00488d88));
      frame.slot_24 = gen_data_00488d8c;
      FUN_003fe424(gen_arru32_004f10e4, gen_str_004a27d8, &frame.slot_28, gen_arru8_004f0f68);
      GT_STORE_P(frame.slot_30 , (u8 *) GT_LOAD_P(void, gen_ptr_00488d80));
      frame.slot_2c = gen_data_00488d84;
      FUN_003fe424(gen_arru32_004f10d4, gen_str_004a27e4, &frame.slot_30, gen_arru8_004f0f68);
      GT_STORE_P(frame.slot_38 , (u8 *) GT_LOAD_P(void, gen_ptr_00488d78));
      frame.slot_34 = gen_data_00488d7c;
      FUN_003fe424(gen_arru32_004f10c4, gen_str_004a27f8, &frame.slot_38, gen_arru8_004f0f68);
      GT_STORE_P(frame.slot_40 , (u8 *) GT_LOAD_P(void, gen_ptr_00488d70));
      frame.slot_3c = gen_data_00488d74;
      FUN_003fe424(gen_arru32_004f10b4, gen_str_004a2804, &frame.slot_40, gen_arru8_004f0f68);
      GT_STORE_P(frame.slot_48 , (u8 *) GT_LOAD_P(void, gen_ptr_00488d68));
      frame.slot_44 = gen_data_00488d6c;
      FUN_003fe424(gen_arru32_004f10a4, gen_str_004a2810, &frame.slot_48, gen_arru8_004f0f68);
      GT_STORE_P(frame.slot_50 , (u8 *) GT_LOAD_P(void, gen_ptr_00488d60));
      frame.slot_4c = gen_data_00488d64;
      FUN_003fe424(gen_arru32_004f1094, gen_str_004a2820, &frame.slot_50, gen_arru8_004f0f68);
      GT_STORE_P(frame.slot_58 , (u8 *) GT_LOAD_P(void, gen_ptr_00488d58));
      frame.slot_54 = gen_data_00488d5c;
      FUN_003fe424(gen_arru32_004f1084, gen_str_004a282c, &frame.slot_58, gen_arru8_004f0f68);
      GT_STORE_P(frame.slot_60 , (u8 *) GT_LOAD_P(void, gen_ptr_00488d50));
      frame.slot_5c = gen_data_00488d54;
      FUN_003fe424(gen_arru32_004f1074, gen_str_004a2838, &frame.slot_60, gen_arru8_004f0f68);
      GT_STORE_P(frame.slot_68 , (u8 *) GT_LOAD_P(void, gen_ptr_00488d48));
      frame.slot_64 = gen_data_00488d4c;
      FUN_003fe424(gen_arru32_004f1064, gen_str_004a2848, &frame.slot_68, gen_arru8_004f0f68);
      GT_STORE_P(frame.slot_70 , (u8 *) GT_LOAD_P(void, gen_ptr_00488d40));
      frame.slot_6c = gen_data_00488d44;
      FUN_003fe424(gen_arru32_004f1054, gen_arru8_004a2850, &frame.slot_70, gen_arru8_004f0f68);
      GT_STORE_P(frame.slot_78 , (u8 *) GT_LOAD_P(void, gen_ptr_00488d38));
      frame.slot_74 = gen_data_00488d3c;
      FUN_003fe424(gen_arru32_004f1044, gen_str_004a2858, &frame.slot_78, gen_arru8_004f0f68);
      GT_STORE_P(frame.slot_80 , (u8 *) GT_LOAD_P(void, gen_ptr_00488d30));
      frame.slot_7c = gen_data_00488d34;
      FUN_003fe424(gen_arru32_004f1034, gen_str_004a286c, &frame.slot_80, gen_arru8_004f0f68);
      GT_STORE_P(frame.slot_88 , (u8 *) GT_LOAD_P(void, gen_ptr_00488d28));
      frame.slot_84 = gen_data_00488d2c;
      FUN_003fe424(gen_arru32_004f1024, gen_str_004a287c, &frame.slot_88, gen_arru8_004f0f68);
      GT_STORE_P(frame.slot_90 , (u8 *) GT_LOAD_P(void, gen_ptr_00488d20));
      frame.slot_8c = gen_data_00488d24;
      FUN_003fe424(gen_arru32_004f1014, gen_str_004a2890, &frame.slot_90, gen_arru8_004f0f68);
      GT_STORE_P(frame.slot_98 , (u8 *) GT_LOAD_P(void, gen_ptr_00488d18));
      frame.slot_94 = gen_data_00488d1c;
      FUN_003fe424(gen_arru32_004f1004, gen_str_004a28a4, &frame.slot_98, gen_arru8_004f0f68);
      GT_STORE_P(frame.slot_a0 , (u8 *) GT_LOAD_P(void, gen_ptr_00488d10));
      frame.slot_9c = gen_data_00488d14;
      FUN_003fe424(gen_arru32_004f0ff4, gen_str_004a28b4, &frame.slot_a0, gen_arru8_004f0f68);
      GT_STORE_P(frame.slot_a8 , (u8 *) GT_LOAD_P(void, gen_ptr_00488d08));
      frame.slot_a4 = gen_data_00488d0c;
      FUN_003fe424(gen_arru32_004f0fe4, gen_str_004a28c4, &frame.slot_a8, gen_arru8_004f0f68);
      GT_STORE_P(frame.slot_b0 , (u8 *) GT_LOAD_P(void, gen_ptr_00488d00));
      frame.slot_ac = gen_data_00488d04;
      FUN_003fe424(gen_arru32_004f0fd4, gen_str_004a28d0, &frame.slot_b0, gen_arru8_004f0f68);
      GT_STORE_P(frame.slot_b8 , (u8 *) GT_LOAD_P(void, gen_ptr_00488cf8));
      frame.slot_b4 = gen_data_00488cfc;
      FUN_003fe424(gen_arru32_004f0fc4, gen_str_004a28dc, &frame.slot_b8, gen_arru8_004f0f68);
      GT_STORE_P(frame.slot_c0 , (u8 *) GT_LOAD_P(void, gen_ptr_00488cf0));
      frame.slot_bc = gen_data_00488cf4;
      FUN_003fe424(gen_arru32_004f0fb4, gen_str_004a28ec, &frame.slot_c0, gen_arru8_004f0f68);
      GT_STORE_P(frame.slot_c8 , (u8 *) GT_LOAD_P(void, gen_ptr_00488ce8));
      frame.slot_c4 = gen_data_00488cec;
      FUN_003fe424(gen_arru32_004f0fa4, gen_str_004a28fc, &frame.slot_c8, gen_arru8_004f0f68);
      GT_STORE_P(frame.slot_d0 , (u8 *) GT_LOAD_P(void, gen_ptr_00488ce0));
      frame.slot_cc = gen_data_00488ce4;
      FUN_003fe424(gen_arru32_004f0f94, gen_str_004a290c, &frame.slot_d0, gen_arru8_004f0f68);
    }
  }
  else
    if ((value == 0) && (value2 == 0xffff))
  {
    sceKernelDeleteLwMutex_00324dc4(gen_arru8_004f110c);
    sceKernelDeleteLwMutex_00324dc4(gen_arru8_004f1134);
    return;
  }
  return;
}
