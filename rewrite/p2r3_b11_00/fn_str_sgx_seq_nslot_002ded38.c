/* GT PSP EBOOT 0x002ded38 - leaf helper */
#include "p2r3_b11_00.h"
u32 fn_str_sgx_seq_nslot_002ded38(u32 value)
{
  FUN_00332018(gen_arru32_0053c930, 0, 0x48);
  FUN_002d4960(value, gen_str_0048d484, gen_arru32_0053c958, 0x20);
  FUN_002d4960(value, gen_str_0048d494, gen_arru32_0053c970, 0x20);
  GT_STORE_P(gen_ptr_0053c954 , (GT_PTR32(void) *) fn_sgxsys_35d9_002d44b4(gen_data_0053c958 * 0x24, 1));
  if (GT_LOAD_P(void, gen_ptr_0053c954) != 0)
  {
    gen_data_0053c940 = 0;
    GT_STORE_P(gen_ptr_0053c938 , (GT_PTR32(void) *) gen_arru8_0053c934);
    gen_data_0053c93c = 0xffffffff;
    GT_STORE_P(gen_ptr_0053c948 , (GT_PTR32(void) *) gen_arru8_0053c944);
    gen_data_0053c94c = 0xffffffff;
    gen_data_0053c950 = 0;
    GT_STORE_P(gen_ptr_0053c934 , (GT_PTR32(void) *) gen_arru8_0053c934);
    GT_STORE_P(gen_ptr_0053c944 , (GT_PTR32(void) *) gen_arru8_0053c944);
    FUN_002d4c18(gen_arru8_0053c944, GT_LOAD_P(void, gen_ptr_0053c954), gen_data_0053c958, 0x24);
    GT_STORE_P(gen_ptr_0053c96c , (GT_PTR32(void) *) fn_sgxsys_35d9_002d44b4(gen_data_0053c970 * 0x8c, 1));
    if (GT_LOAD_P(void, gen_ptr_0053c96c) != 0)
    {
      gen_data_0053c964 = 0xffffffff;
      GT_STORE_P(gen_ptr_0053c960 , (GT_PTR32(void) *) gen_arru8_0053c95c);
      gen_data_0053c968 = 0;
      GT_STORE_P(gen_ptr_0053c95c , (GT_PTR32(void) *) gen_arru8_0053c95c);
      FUN_002d4c18(gen_arru8_0053c95c, GT_LOAD_P(void, gen_ptr_0053c96c), gen_data_0053c970, 0x8c);
      gen_data_0053c930 = 1;
      return 1;
    }
  }
  if (GT_LOAD_P(void, gen_ptr_0053c96c) != 0)
  {
    FUN_70d5_002d45c8(GT_LOAD_P(void, gen_ptr_0053c96c), 0);
  }
  if (GT_LOAD_P(void, gen_ptr_0053c954) != 0)
  {
    FUN_1eba_002d45c8(GT_LOAD_P(void, gen_ptr_0053c954));
  }
  return 0;
}
