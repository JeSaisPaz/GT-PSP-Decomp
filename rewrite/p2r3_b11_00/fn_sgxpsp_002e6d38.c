/* GT PSP EBOOT 0x002e6d38 - leaf helper */
#include "p2r3_b11_00.h"
u32 fn_sgxpsp_002e6d38(u32 value)
{
  Frame_002e6d38 frame;
  u8 word;
  s32 offset;
  s32 delta;
  u32 result;
  s8 *aux_ptr;
  frame.slot_4c = 0x100;
  frame.slot_3c = 0x10;
  frame.slot_2c[0] = 1000;
  frame.slot_50 = 0;
  frame.slot_40 = 0;
  frame.slot_30 = 1;
  FUN_00332018(gen_arru32_0053dad0, 0, 0x568);
  gen_data_0053df8c = 1;
  gen_data_0053dadc = 0xffffffff;
  FUN_002d4960(value, gen_str_0048ddec, gen_arru32_0053dad4, 1);
  FUN_002d4960(value, gen_str_0048de00, gen_arru32_0053df68, 1);
  FUN_02ec_002d4960(value, gen_str_0048de10, &frame.slot_50, 0x20);
  FUN_002d4960(value, gen_str_0048de24, &frame.slot_4c, 0x100);
  FUN_02ec_002d4960(value, gen_str_0048de38, &frame.slot_48, 2);
  FUN_02ec_002d4960(value, gen_str_0048de4c, &frame.slot_44, 2);
  FUN_02ec_002d4960(value, gen_str_0048de60, &frame.slot_40, frame.slot_48 + frame.slot_44);
  FUN_002d4960(value, gen_str_0048de74, gen_arru32_0053df3c, 0x10);
  FUN_002d4960(value, gen_str_0048de84, gen_arru32_0053df38, 1);
  FUN_002d4960(value, gen_str_0048de94, gen_arru32_0053df40, 0xc000);
  FUN_002d4960(value, gen_str_0048dea8, gen_arru32_0053dfa8, 0);
  FUN_002d4960(value, gen_str_0048deb8, &frame.slot_3c, 0x10);
  FUN_002d4960(value, gen_str_0048dec8, &frame.slot_38, 0);
  FUN_002d4960(value, gen_str_0048ded8, &frame.slot_34, 1);
  FUN_02ec_002d4960(value, gen_str_0048dee8, &frame.slot_30, 0);
  FUN_002d4960(value, gen_str_0048defc, frame.slot_2c, 1000);
  FUN_002d4960(value, gen_str_0048df10, gen_arru32_0053db64, 0x4000);
  FUN_002d4960(value, gen_str_0048df24, gen_arru32_0053db00, 1);
  word = frame.slot_50 < 0;
  if (0x20 < frame.slot_50)
  {
    frame.slot_50 = 0x20;
  }
  if (word)
  {
    frame.slot_50 = 0;
  }
  if (gen_data_0053db00 == 1)
  {
    GT_STORE_P(gen_ptr_0053db08 , (GT_PTR32(void) *) (gen_func_002e7798));
    GT_STORE_P(gen_ptr_0053db04 , (void *) (gen_func_002e7770));
  }
  else
    if (((s32) gen_data_0053db00) < 2)
  {
    if (gen_data_0053db00 == 0)
    {
      GT_STORE_P(gen_ptr_0053db08 , (void *) ((GenCode ) gen_code_002e7734));
      GT_STORE_P(gen_ptr_0053db04 , (void *) ((GenCode ) gen_code_002e76ec));
    }
  }
  else
    if (gen_data_0053db00 == 2)
  {
    GT_STORE_P(gen_ptr_0053db08 , (GT_PTR32(void) *) ((s32) 0x2e77e4));
    GT_STORE_P(gen_ptr_0053db04 , (GT_PTR32(void) *) (gen_func_002e77bc));
  }
  gen_data_0053dadc = sceKernelCreateSema_00476998(gen_str_0048df34, 0, 1, 1, 0);
  if (gen_data_0053dadc < 0)
  {
    if ((gen_data_004dbb3c & 1) == 0)
      goto label_1;
    aux_ptr = (void *) gen_str_0048df90;
    result = 0x20f;
  }
  else
  {
    offset = sceKernelCreateLwMutex_00476ab0(gen_arru8_0053dae0, gen_str_0048df40, 0, 0, 0);
    if (offset < 0)
    {
      if ((gen_data_004dbb3c & 1) == 0)
        goto label_1;
      aux_ptr = (void *) gen_str_0048df70;
      result = 0x21c;
    }
    else
    {
      offset = FUN_0037e420();
      if (offset == 0)
      {
        offset = fn_sgxpsp_002ea144(value, frame.slot_40);
        if ((((offset != 0) && ((offset = fn_sgxpsp_002ebe28(value), offset != 0))) && ((gen_data_0053df68 == 0) || ((offset = fn_sgxpsp_002e8030(frame.slot_50, frame.slot_4c), offset != 0)))) && (((gen_data_0053df38 == 0) || ((offset = fn_sgxpsp_702e_002e88c0(frame.slot_40, frame.slot_48, frame.slot_44), offset != 0))) && ((offset = FUN_002e542c(frame.slot_50 + frame.slot_40), offset != 0))))
        {
          offset = FUN_002e5540(0, 0, 0);
          delta = FUN_92ff_002e5540(1, offset, frame.slot_50);
          FUN_92ff_002e5540(2, offset + delta, frame.slot_40);
          GT_STORE_P(gen_ptr_0053db6c , (GT_PTR32(void) *) FUN_002e5528());
          gen_data_0053db70 = FUN_002e5534();
          offset = 0;
          if (0 < frame.slot_50)
          {
            delta = 0;
            do
            {
              *((s32 *) ((delta + GT_LOAD_P(void, gen_ptr_0053db6c)) + 0x1c)) = offset;
              offset = offset + 1;
              delta = delta + 0x38;
            }
            while (offset < frame.slot_50);
          }
          gen_data_0053db60 = 1;
          if (frame.slot_30 == 0)
          {
            offset = fn_sgxpsp_002e7b0c(gen_arru32_0053db0c, 0, frame.slot_3c, frame.slot_38, frame.slot_4c, 0, 0);
            if (offset != 0)
            {
              gen_data_0053dad0 = 1;
              gen_data_0053db5c = 1;
              return 1;
            }
          }
          else
          {
            offset = fn_sgxpsp_002e7b0c(gen_arru32_0053db0c, 1, frame.slot_3c, frame.slot_38, frame.slot_4c, 0, 0);
            if ((offset != 0) && ((offset = fn_sgxpsp_fcd5_002e7b0c(gen_arru32_0053db34, 2, frame.slot_3c, frame.slot_34, 0x400, 1, frame.slot_2c[0]), offset != 0)))
            {
              gen_data_0053dad0 = 1;
              gen_data_0053db5c = 2;
              return 1;
            }
          }
        }
        goto label_1;
      }
      if ((gen_data_004dbb3c & 1) == 0)
        goto label_1;
      aux_ptr = (void *) gen_str_0048df5c;
      result = 0x224;
    }
  }
  fn_str_s_s_d_s_002d43b8(GT_LOAD_P(void, gen_ptr_004dbb40), gen_str_0048df50, result, aux_ptr);
  label_1:
  gen_data_0053db60 = 0;

  FUN_002e7cb8(gen_arrs32_0053db34);
  FUN_002e7cb8(gen_arrs32_0053db0c);
  FUN_002e54dc();
  FUN_002e8d60();
  if (gen_data_0053df68 != 0)
  {
    FUN_002e81a4();
  }
  FUN_002ebf5c();
  FUN_002ea490();
  FUN_0037effc();
  sceKernelDeleteLwMutex_00476a38(gen_arru8_0053dae0);
  if ((-1) < gen_data_0053dadc)
  {
    sceKernelDeleteSema_004769e0(gen_data_0053dadc);
  }
  return 0;
}
