/* GT PSP EBOOT 0x002e7d10 - leaf helper */
#include "g2m_b11.h"
u32 fn_sgxpsp_002e7d10(u32 value, Arg1Object_353068 *value2)
{
  u32 result;
  u32 state;
  void *aux_ptr;
  s32 status;
  u32 word;
  FnPtr_002e7d10_gen_ptr_0053db68 data_word;
  (void) value;
  if (gen_data_0053dad4 == 1)
  {
    status = sceAudioOutput2Reserve_00476b88(value2->u32_10);
    if (status == 0)
    {
      if ((gen_data_004dbb3c & 4) != 0)
      {
        FUN_002d4464(gen_str_0048e044);
      }
    }
    else
      if ((gen_data_004dbb3c & 1) == 0)
    {
      gen_data_0053dad4 = 0;
    }
    else
    {
      fn_str_s_s_d_s_9c4c_002d43b8(GT_LOAD_P(void, gen_ptr_004dbb40), gen_str_0048df50, 0x476, gen_str_0048e064, status);
      gen_data_0053dad4 = 0;
    }
  }
  if (gen_data_0053dad4 == 0)
  {
    FUN_0037ee54(value2->u32_14, value2->u32_10);
    FUN_0037eec4(value2->u32_14, 0x8000, 0x8000);
    FUN_0037f1bc(value2->u32_14, 0);
    if ((gen_data_004dbb3c & 4) != 0)
    {
      FUN_002d4464(gen_str_0048e02c);
    }
  }
  word = 0;
  while (gen_data_0053db60 != 0)
  {
    status = 1;
    aux_ptr = ((u8 *) GT_LOAD_P(void, value2->voidptr_24)) + ((value2->s32_10 * word) * 4);
    if (value2->s32_18 == 0)
    {
      state = value2->u32_4;
    }
    else
    {
      sceDisplayWaitVblank_00476c10();
      sceKernelDelayThread_00476988(value2->u32_1c);
      state = value2->u32_4;
    }
    if ((state == 0) || (state == 2))
    {
      if (gen_data_0053df38 != 0)
      {
        status = FUN_002e9d28(aux_ptr, value2->u32_10, 1);
      }
      status = FUN_002ebfe0(aux_ptr, value2->u32_10, status);
      state = value2->u32_4;
    }
    if ((state < 2) && (gen_data_0053df68 != 0))
    {
      fn_sgxpsp_002e8210(aux_ptr, status);
      status = 0;
    }
    if (status != 0)
    {
      FUN_00332018(aux_ptr, 0, value2->s32_10 << 2);
    }
    data_word = GT_LOAD_FN(FnPtr_002e7d10_gen_ptr_0053db68, gen_ptr_0053db68);
    if (data_word != 0)
    {
      data_word(aux_ptr, value2->u32_10);
    }
    sceKernelDcacheWritebackInvalidateAll_00476ae0();
    if (gen_data_0053dad4 == 0)
    {
      FUN_0037ef94(value2->u32_14, 0x8000, 0x8000, aux_ptr);
    }
    else
    {
      sceAudioOutput2OutputBlocking_00476b90(0x8000, aux_ptr);
    }
    word = word ^ 1;
  }

  if (gen_data_0053dad4 == 0)
  {
    FUN_9718_0037ef94(value2->u32_14, 0x8000, 0x8000, 0);
  }
  else
    if (gen_data_0053dad4 == 1)
  {
    sceAudioOutput2OutputBlocking_9332_00476b90(0x8000, 0);
    sceAudioOutput2Release_00476b98();
  }
  if ((gen_data_004dbb3c & 4) != 0)
  {
    result = sceKernelGetThreadStackFreeSize_00476a28(0);
    FUN_2d65_002d4464(gen_str_0048e014, result, gen_data_0053db64);
  }
  return 0;
}
