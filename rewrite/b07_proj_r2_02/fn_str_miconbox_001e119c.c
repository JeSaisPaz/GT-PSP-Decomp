/* GT PSP EBOOT 0x001e119c - leaf helper */
#include "b07_proj_r2_02.h"
void fn_str_miconbox_001e119c(s32 value, s32 value2)
{
  Frame_001e119c frame;
  if (value == 1)
  {
    if (value2 == 0xffff)
    {
      thunk_FUN_003304b0(gen_arru8_004f175c);
      thunk_FUN_003304b0(gen_arru8_004f1734);
      FUN_0028e114(gen_arru32_004f1638, gen_str_004a38e0, 0x1f0, gt_u32_from_ptr((const void *)gen_func_001e0d24), gen_code_001e54f8, gen_code_001e0d48);
      FUN_00179534(gen_arru32_004f1628, gen_str_004a38e0, gt_u32_from_ptr((const void *)gen_func_001e27dc), gt_u32_from_ptr((const void *)gen_func_001e2798));
      GT_STORE_P(frame.slot_18 , (u8 *) GT_LOAD_P(void, gen_ptr_00489680));
      frame.slot_14 = gen_data_00489684;
      FUN_00405694(gen_arru32_004f1724, gen_str_004a38ec, &frame.slot_18, gen_arru8_004f1628);
      GT_STORE_P(frame.slot_20 , (u8 *) GT_LOAD_P(void, gen_ptr_00489678));
      frame.slot_1c = gen_data_0048967c;
      FUN_00405694(gen_arru32_004f1714, gen_str_004a38f8, &frame.slot_20, gen_arru8_004f1628);
      GT_STORE_P(frame.slot_28 , (u8 *) GT_LOAD_P(void, gen_ptr_00489670));
      frame.slot_24 = gen_data_00489674;
      FUN_00405694(gen_arru32_004f1704, gen_str_004a3904, &frame.slot_28, gen_arru8_004f1628);
      GT_STORE_P(frame.slot_30 , (u8 *) GT_LOAD_P(void, gen_ptr_00489668));
      frame.slot_2c = gen_data_0048966c;
      FUN_00405694(gen_arru32_004f16f4, gen_str_004a3918, &frame.slot_30, gen_arru8_004f1628);
      GT_STORE_P(frame.slot_38 , (u8 *) GT_LOAD_P(void, gen_ptr_00489660));
      frame.slot_34 = gen_data_00489664;
      FUN_00405694(gen_arru32_004f16e4, gen_str_004a3924, &frame.slot_38, gen_arru8_004f1628);
      GT_STORE_P(frame.slot_40 , (u8 *) GT_LOAD_P(void, gen_ptr_00489658));
      frame.slot_3c = gen_data_0048965c;
      FUN_00405694(gen_arru32_004f16d4, gen_str_004a3930, &frame.slot_40, gen_arru8_004f1628);
      GT_STORE_P(frame.slot_48 , (u8 *) GT_LOAD_P(void, gen_ptr_00489650));
      frame.slot_44 = gen_data_00489654;
      FUN_00405694(gen_arru32_004f16c4, gen_str_004a3940, &frame.slot_48, gen_arru8_004f1628);
      GT_STORE_P(frame.slot_50 , (u8 *) GT_LOAD_P(void, gen_ptr_00489648));
      frame.slot_4c = gen_data_0048964c;
      FUN_00405694(gen_arru32_004f16b4, gen_str_004a3950, &frame.slot_50, gen_arru8_004f1628);
      GT_STORE_P(frame.slot_58 , (u8 *) GT_LOAD_P(void, gen_ptr_00489640));
      frame.slot_54 = gen_data_00489644;
      FUN_00405694(gen_arru32_004f16a4, gen_str_004a395c, &frame.slot_58, gen_arru8_004f1628);
      GT_STORE_P(frame.slot_60 , (u8 *) GT_LOAD_P(void, gen_ptr_00489638));
      frame.slot_5c = gen_data_0048963c;
      FUN_00405694(gen_arru32_004f1694, gen_str_004a3968, &frame.slot_60, gen_arru8_004f1628);
      GT_STORE_P(frame.slot_68 , (u8 *) GT_LOAD_P(void, gen_ptr_00489630));
      frame.slot_64 = gen_data_00489634;
      FUN_00405694(gen_arru32_004f1684, gen_str_004a3978, &frame.slot_68, gen_arru8_004f1628);
      GT_STORE_P(frame.slot_70 , (u8 *) GT_LOAD_P(void, gen_ptr_00489628));
      frame.slot_6c = gen_data_0048962c;
      FUN_00405694(gen_arru32_004f1674, gen_str_004a3980, &frame.slot_70, gen_arru8_004f1628);
      GT_STORE_P(frame.slot_78 , (u8 *) GT_LOAD_P(void, gen_ptr_00489620));
      frame.slot_74 = gen_data_00489624;
      FUN_00405694(gen_arru32_004f1664, gen_str_004a3994, &frame.slot_78, gen_arru8_004f1628);
      GT_STORE_P(frame.slot_80 , (u8 *) GT_LOAD_P(void, gen_ptr_00489618));
      frame.slot_7c = gen_data_0048961c;
      FUN_00405694(gen_arru32_004f1654, gen_str_004a39a4, &frame.slot_80, gen_arru8_004f1628);
    }
  }
  else
    if ((value == 0) && (value2 == 0xffff))
  {
    sceKernelDeleteLwMutex_00324dc4(gen_arru8_004f1734);
    sceKernelDeleteLwMutex_00324dc4(gen_arru8_004f175c);
    return;
  }
  return;
}
