/* GT PSP EBOOT 0x001d6994 - leaf helper */
#include "b07_proj_r2_01.h"
void fn_str_from_disk_001d6994(s32 value, s32 value2)
{
  Frame_001d6994 frame;
  if (value == 1)
  {
    if (value2 == 0xffff)
    {
      thunk_FUN_003304b0(gen_arru8_004f1428);
      thunk_FUN_003304b0(gen_arru8_004f1400);
      FUN_0306_0028e114(gen_arru32_004f131c, gen_str_004a3434, 0x1c0, gen_code_001d68c4, gen_code_001d7b5c, gen_code_001d68e8);
      gen_data_004daab8 = gen_data_00488c28;
      gen_data_004daac0 = gen_data_00488c24;
      gen_data_004daac8 = gen_data_00488c20;
      gen_data_004daad0 = gen_data_00488c1c;
      gen_data_004daad8 = gen_data_00488c18;
      gen_data_004daae0 = gen_data_00488c14;
      gen_data_004daae8 = gen_data_00488c10;
      gen_data_004daaf0 = gen_data_00488c0c;
      gen_data_004daaf8 = gen_data_00488c08;
      gen_data_004dab00 = gen_data_00488c04;
      gen_data_004dab08 = gen_data_00488c00;
      FUN_0031c95c(gen_arru32_004f13f8, gen_arru8_004daab8, 0xb);
      FUN_00179534(gen_arru32_004f130c, gen_str_004a3434, gt_u32_from_ptr((const void *)gen_func_001d80ec), gt_u32_from_ptr((const void *)gen_func_001d778c));
      GT_STORE_P(frame.slot_18 , (u8 *) GT_LOAD_P(void, gen_ptr_00489364));
      frame.slot_14 = gen_data_00489368;
      FUN_0040245c(gen_arru32_004f13e8, gen_str_004a3440, &frame.slot_18, gen_arru8_004f130c);
      GT_STORE_P(frame.slot_20 , (u8 *) GT_LOAD_P(void, gen_ptr_0048935c));
      frame.slot_1c = gen_data_00489360;
      FUN_0040245c(gen_arru32_004f13d8, gen_str_004a344c, &frame.slot_20, gen_arru8_004f130c);
      GT_STORE_P(frame.slot_28 , (u8 *) GT_LOAD_P(void, gen_ptr_00489354));
      frame.slot_24 = gen_data_00489358;
      FUN_0040245c(gen_arru32_004f13c8, gen_str_004a3454, &frame.slot_28, gen_arru8_004f130c);
      GT_STORE_P(frame.slot_30 , (u8 *) GT_LOAD_P(void, gen_ptr_0048934c));
      frame.slot_2c = gen_data_00489350;
      FUN_0040245c(gen_arru32_004f13b8, gen_str_004a345c, &frame.slot_30, gen_arru8_004f130c);
      GT_STORE_P(frame.slot_38 , (u8 *) GT_LOAD_P(void, gen_ptr_00489344));
      frame.slot_34 = gen_data_00489348;
      FUN_0040245c(gen_arru32_004f13a8, gen_str_004a3468, &frame.slot_38, gen_arru8_004f130c);
      GT_STORE_P(frame.slot_40 , (u8 *) GT_LOAD_P(void, gen_ptr_0048933c));
      frame.slot_3c = gen_data_00489340;
      FUN_0040245c(gen_arru32_004f1398, gen_str_004a3474, &frame.slot_40, gen_arru8_004f130c);
      GT_STORE_P(frame.slot_48 , (u8 *) GT_LOAD_P(void, gen_ptr_00489334));
      frame.slot_44 = gen_data_00489338;
      FUN_0040245c(gen_arru32_004f1388, gen_str_004a3480, &frame.slot_48, gen_arru8_004f130c);
      GT_STORE_P(frame.slot_50 , (u8 *) GT_LOAD_P(void, gen_ptr_0048932c));
      frame.slot_4c = gen_data_00489330;
      FUN_0040245c(gen_arru32_004f1378, gen_str_004a3490, &frame.slot_50, gen_arru8_004f130c);
      GT_STORE_P(frame.slot_58 , (u8 *) GT_LOAD_P(void, gen_ptr_00489324));
      frame.slot_54 = gen_data_00489328;
      FUN_0040245c(gen_arru32_004f1368, gen_str_004a349c, &frame.slot_58, gen_arru8_004f130c);
      GT_STORE_P(frame.slot_60 , (u8 *) GT_LOAD_P(void, gen_ptr_0048931c));
      frame.slot_5c = gen_data_00489320;
      FUN_0040245c(gen_arru32_004f1358, gen_str_004a34a8, &frame.slot_60, gen_arru8_004f130c);
      GT_STORE_P(frame.slot_68 , (u8 *) GT_LOAD_P(void, gen_ptr_00489314));
      frame.slot_64 = gen_data_00489318;
      FUN_0040245c(gen_arru32_004f1348, gen_str_004a34b4, &frame.slot_68, gen_arru8_004f130c);
      GT_STORE_P(frame.slot_70 , (u8 *) GT_LOAD_P(void, gen_ptr_0048930c));
      frame.slot_6c = gen_data_00489310;
      FUN_0040245c(gen_arru32_004f1338, gen_str_004a34bc, &frame.slot_70, gen_arru8_004f130c);
    }
  }
  else
    if ((value == 0) && (value2 == 0xffff))
  {
    sceKernelDeleteLwMutex_00324dc4(gen_arru8_004f1400);
    sceKernelDeleteLwMutex_00324dc4(gen_arru8_004f1428);
    return;
  }
  return;
}
