/* GT PSP EBOOT 0x002eab08 - leaf helper */
#include "g2m_b11.h"
u32 gen_g2m_b11_002eab08(void)
{
  u32 word;
  u32 result;
  LocalView_g2m_b11_002eab08_ptr *object_ptr;
  while (sceKernelWaitSema_00476a20(gen_data_0053dfc0, 1, 0), gen_data_0053dfb8 != 0)
  {
    sceKernelWaitSema_0670_00476a20(gen_data_0053dfc8, 1, 0);
    object_ptr = (void *) (((u8 *) GT_LOAD_P(void, gen_ptr_0053dfd0)) + (gen_data_0053dfdc * 0x20));
    gen_data_0053dfe4 = object_ptr->u32_0;
    gen_data_0053dfdc = GenSrem(gen_data_0053dfdc + 1, gen_data_0053dfd4);
    gen_data_0053dfe8 = object_ptr->u32_4;
    gen_data_0053dfec = object_ptr->u32_8;
    GT_STORE_P(gen_ptr_0053dff0 , (void *) GT_LOAD_P(u8, object_ptr->ptr_c));
    GT_STORE_P(gen_ptr_0053dff4 , (void *) GT_LOAD_P(u8, object_ptr->ptr_10));
    gen_data_0053dff8 = object_ptr->u32_14;
    gen_data_0053dffc = object_ptr->u32_18;
    gen_data_0053e000 = object_ptr->u32_1c;
    if (gen_data_0053dfd4 == 0)
    {
      GenTrap();
    }
    gen_data_0053dfe0 = gen_data_0053dfe0 + (-1);
    sceKernelSignalSema_00476a08(gen_data_0053dfc8, 1);
    sceKernelSignalSema_00476a08(gen_data_0053dfc4, 1);
    if (gen_data_0053dfe8 == 1)
    {
      fn_sgxpsp_002ea8c0(gen_data_0053dfec, GT_LOAD_P(void, gen_ptr_0053dff0), gen_arru8_0053e000);
    }
    else
      if (((s32) gen_s32_0053dfe8) < 2)
    {
      if (gen_data_0053dfe8 == 0)
      {
        fn_sgxpsp_002ea744(gen_data_0053dfec, GT_LOAD_P(void, gen_ptr_0053dff0), GT_LOAD_P(void, gen_ptr_0053dff4), gen_arrs32_0053e000);
      }
    }
    else
      if (gen_data_0053dfe8 == 2)
    {
      fn_sgxpsp_002ea934(gen_data_0053dfec, gen_arru32_0053dff0, GT_LOAD_P(void, gen_ptr_0053dff4), gen_data_0053dff8, gen_data_0053dffc, gen_arrs32_0053e000);
    }
    sceKernelWaitSema_deaa_00476a20(gen_data_0053dfc8, 1, 0);
    word = gen_data_0053dfe4;
    gen_data_0053dfe4 = 0xffffffff;
    gen_data_0053dfe8 = 0xffffffff;
    sceKernelSignalSema_00476a08(gen_data_0053dfc8, 1);
    sceKernelSetEventFlag_004769a0(gen_data_0053dfcc, 1 << (word & 0x1f));
  }

  if ((gen_data_004dbb3c & 4) != 0)
  {
    result = sceKernelGetThreadStackFreeSize_00476a28(0);
    FUN_2d65_002d4464(gen_str_0048e538, result, gen_data_0053dfb4);
  }
  return 0;
}
