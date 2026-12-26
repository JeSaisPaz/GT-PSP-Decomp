/* GT PSP EBOOT 0x001dbad4 - leaf helper */
#include "b07_proj_r2_02.h"
void fn_str_texcoord_001dbad4(s32 value, s32 value2)
{
  Frame_001dbad4 frame;
  if (value == 1)
  {
    if (value2 == 0xffff)
    {
      thunk_FUN_003304b0(gen_arru8_004f15fc);
      FUN_0306_0028e114(gen_arru32_004f1460, gen_str_004a3610, 0x230, gen_code_001db9f8, gen_code_001deda4, gen_code_001dba1c);
      FUN_0031c95c(gen_arru32_004f15f4, gen_arru8_0048942c, 2);
      FUN_0031c95c(gen_arru32_004f15ec, gen_arru8_0048941c, 2);
      FUN_00179534(gen_arru32_004f1450, gen_str_004a3610, gt_u32_from_ptr((const void *)gen_func_001def68), gt_u32_from_ptr((const void *)gen_func_001def24));
      GT_STORE_P(frame.slot_20 , (u8 *) GT_LOAD_P(void, gen_ptr_004894f8));
      frame.slot_1c = gen_data_004894fc;
      FUN_0040400c(gen_arru32_004f15dc, gen_str_004a361c, &frame.slot_20, gen_arru8_004f1450);
      GT_STORE_P(frame.slot_28 , (u8 *) GT_LOAD_P(void, gen_ptr_004894f0));
      frame.slot_24 = gen_data_004894f4;
      FUN_0040400c(gen_arru32_004f15cc, gen_str_004a3628, &frame.slot_28, gen_arru8_004f1450);
      GT_STORE_P(frame.slot_30 , (u8 *) GT_LOAD_P(void, gen_ptr_004894e8));
      frame.slot_2c = gen_data_004894ec;
      FUN_0040400c(gen_arru32_004f15bc, gen_str_004a3644, &frame.slot_30, gen_arru8_004f1450);
      GT_STORE_P(frame.slot_38 , (u8 *) GT_LOAD_P(void, gen_ptr_004894e0));
      frame.slot_34 = gen_data_004894e4;
      FUN_0040400c(gen_arru32_004f15ac, gen_str_004a365c, &frame.slot_38, gen_arru8_004f1450);
      GT_STORE_P(frame.slot_40 , (u8 *) GT_LOAD_P(void, gen_ptr_004894d8));
      frame.slot_3c = gen_data_004894dc;
      FUN_0040400c(gen_arru32_004f159c, gen_str_004a3664, &frame.slot_40, gen_arru8_004f1450);
      GT_STORE_P(frame.slot_48 , (u8 *) GT_LOAD_P(void, gen_ptr_004894d0));
      frame.slot_44 = gen_data_004894d4;
      FUN_0040400c(gen_arru32_004f158c, gen_str_004a366c, &frame.slot_48, gen_arru8_004f1450);
      GT_STORE_P(frame.slot_50 , (u8 *) GT_LOAD_P(void, gen_ptr_004894c8));
      frame.slot_4c = gen_data_004894cc;
      FUN_0040400c(gen_arru32_004f157c, gen_str_004a3678, &frame.slot_50, gen_arru8_004f1450);
      GT_STORE_P(frame.slot_58 , (u8 *) GT_LOAD_P(void, gen_ptr_004894c0));
      frame.slot_54 = gen_data_004894c4;
      FUN_0040400c(gen_arru32_004f156c, gen_str_004a3688, &frame.slot_58, gen_arru8_004f1450);
      GT_STORE_P(frame.slot_60 , (u8 *) GT_LOAD_P(void, gen_ptr_004894b8));
      frame.slot_5c = gen_data_004894bc;
      FUN_0040400c(gen_arru32_004f155c, gen_str_004a3694, &frame.slot_60, gen_arru8_004f1450);
      GT_STORE_P(frame.slot_68 , (u8 *) GT_LOAD_P(void, gen_ptr_004894b0));
      frame.slot_64 = gen_data_004894b4;
      FUN_0040400c(gen_arru32_004f154c, gen_str_004a36a8, &frame.slot_68, gen_arru8_004f1450);
      GT_STORE_P(frame.slot_70 , (u8 *) GT_LOAD_P(void, gen_ptr_004894a8));
      frame.slot_6c = gen_data_004894ac;
      FUN_0040400c(gen_arru32_004f153c, gen_str_004a36bc, &frame.slot_70, gen_arru8_004f1450);
      GT_STORE_P(frame.slot_78 , (u8 *) GT_LOAD_P(void, gen_ptr_004894a0));
      frame.slot_74 = gen_data_004894a4;
      FUN_0040400c(gen_arru32_004f152c, gen_str_004a36cc, &frame.slot_78, gen_arru8_004f1450);
      GT_STORE_P(frame.slot_80 , (u8 *) GT_LOAD_P(void, gen_ptr_00489498));
      frame.slot_7c = gen_data_0048949c;
      FUN_0040400c(gen_arru32_004f151c, gen_str_004a36dc, &frame.slot_80, gen_arru8_004f1450);
      GT_STORE_P(frame.slot_88 , (u8 *) GT_LOAD_P(void, gen_ptr_00489490));
      frame.slot_84 = gen_data_00489494;
      FUN_0040400c(gen_arru32_004f150c, gen_str_004a36ec, &frame.slot_88, gen_arru8_004f1450);
      GT_STORE_P(frame.slot_90 , (u8 *) GT_LOAD_P(void, gen_ptr_00489488));
      frame.slot_8c = gen_data_0048948c;
      FUN_0040400c(gen_arru32_004f14fc, gen_str_004a36fc, &frame.slot_90, gen_arru8_004f1450);
      GT_STORE_P(frame.slot_98 , (u8 *) GT_LOAD_P(void, gen_ptr_00489480));
      frame.slot_94 = gen_data_00489484;
      FUN_0040400c(gen_arru32_004f14ec, gen_str_004a3708, &frame.slot_98, gen_arru8_004f1450);
      GT_STORE_P(frame.slot_a0 , (u8 *) GT_LOAD_P(void, gen_ptr_00489478));
      frame.slot_9c = gen_data_0048947c;
      FUN_0040400c(gen_arru32_004f14dc, gen_str_004a3714, &frame.slot_a0, gen_arru8_004f1450);
      GT_STORE_P(frame.slot_a8 , (u8 *) GT_LOAD_P(void, gen_ptr_00489470));
      frame.slot_a4 = gen_data_00489474;
      FUN_0040400c(gen_arru32_004f14cc, gen_str_004a371c, &frame.slot_a8, gen_arru8_004f1450);
      GT_STORE_P(frame.slot_b0 , (u8 *) GT_LOAD_P(void, gen_ptr_00489468));
      frame.slot_ac = gen_data_0048946c;
      FUN_0040400c(gen_arru32_004f14bc, gen_str_004a3724, &frame.slot_b0, gen_arru8_004f1450);
      GT_STORE_P(frame.slot_b8 , (u8 *) GT_LOAD_P(void, gen_ptr_00489460));
      frame.slot_b4 = gen_data_00489464;
      FUN_0040400c(gen_arru32_004f14ac, gen_str_004a3734, &frame.slot_b8, gen_arru8_004f1450);
      GT_STORE_P(frame.slot_c0 , (u8 *) GT_LOAD_P(void, gen_ptr_00489458));
      frame.slot_bc = gen_data_0048945c;
      FUN_0040400c(gen_arru32_004f149c, gen_str_004a3744, &frame.slot_c0, gen_arru8_004f1450);
      GT_STORE_P(frame.slot_c8 , (u8 *) GT_LOAD_P(void, gen_ptr_00489450));
      frame.slot_c4 = gen_data_00489454;
      FUN_0040400c(gen_arru32_004f148c, gen_str_004a3750, &frame.slot_c8, gen_arru8_004f1450);
      GT_STORE_P(frame.slot_d0 , (u8 *) GT_LOAD_P(void, gen_ptr_00489448));
      frame.slot_cc = gen_data_0048944c;
      FUN_0040400c(gen_arru32_004f147c, gen_str_004a3760, &frame.slot_d0, gen_arru8_004f1450);
    }
  }
  else
    if ((value == 0) && (value2 == 0xffff))
  {
    sceKernelDeleteLwMutex_00324dc4(gen_arru8_004f15fc);
    return;
  }
  return;
}
