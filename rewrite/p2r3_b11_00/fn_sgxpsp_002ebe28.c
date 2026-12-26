/* GT PSP EBOOT 0x002ebe28 - leaf helper */
#include "p2r3_b11_00.h"
u32 fn_sgxpsp_002ebe28(u32 value)
{
  FUN_002d4960(value, gen_str_0048e5d4, gen_arru32_0053e014, 2);
  GT_STORE_P(gen_ptr_0053e010 , (GT_PTR32(void) *) fn_sgxsys_35d9_002d44b4(gen_data_0053e014 << 6, 1));
  if (GT_LOAD_P(void, gen_ptr_0053e010) != 0)
  {
    GT_STORE_P(gen_ptr_0053e028 , (GT_PTR32(void) *) gen_arru8_0053e028);
    gen_data_0053e030 = 0xffffffff;
    gen_data_0053e024 = 0;
    GT_STORE_P(gen_ptr_0053e01c , (GT_PTR32(void) *) gen_arru8_0053e018);
    gen_data_0053e020 = 0xffffffff;
    GT_STORE_P(gen_ptr_0053e02c , (GT_PTR32(void) *) gen_arru8_0053e028);
    gen_data_0053e034 = 0;
    GT_STORE_P(gen_ptr_0053e018 , (GT_PTR32(void) *) gen_arru8_0053e018);
    FUN_002d4c18(gen_arru8_0053e028, GT_LOAD_P(void, gen_ptr_0053e010), gen_data_0053e014, 0x40);
    gen_data_0053e008 = sceKernelCreateSema_00476998(gen_str_0048e5e4, 0, 1, 1, 0);
    if (((-1) < ((s32) gen_data_0053e008)) && ((gen_data_0053e00c = sceKernelCreateEventFlag_00476a30(gen_str_0048e5f0, 0x200, 0, 0), (-1) < ((s32) gen_data_0053e00c))))
    {
      return 1;
    }
    if ((gen_data_004dbb3c & 1) != 0)
    {
      fn_str_s_s_d_s_002d43b8(GT_LOAD_P(void, gen_ptr_004dbb40), gen_str_0048df50, 0xf3b, gen_str_0048e5fc);
    }
  }
  FUN_002ebf5c();
  return 0;
}
