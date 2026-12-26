/* GT PSP EBOOT 0x002d73e8 - leaf helper */
#include "p2r3_b11_00.h"
u32 fn_str_sgx_res_nslot_002d73e8(u32 value)
{
  u8 word;
  FUN_00332018(gen_arru32_0053c628, 0, 0x4c);
  FUN_002d4960(value, gen_str_0048cd6c, gen_arru32_0053c630, 0x40);
  GT_STORE_P(gen_ptr_0053c62c , (GT_PTR32(void) *) fn_sgxsys_35d9_002d44b4(gen_data_0053c630 * 0x1a8, 1));
  word = GT_LOAD_P(void, gen_ptr_0053c62c) != 0;
  if (word)
  {
    gen_data_0053c63c = 0xffffffff;
    gen_data_0053c640 = 0;
    GT_STORE_P(gen_ptr_0053c648 , (GT_PTR32(void) *) gen_arru8_0053c644);
    gen_data_0053c64c = 0xffffffff;
    gen_data_0053c650 = 0;
    GT_STORE_P(gen_ptr_0053c638 , (GT_PTR32(void) *) gen_arru8_0053c634);
    GT_STORE_P(gen_ptr_0053c644 , (GT_PTR32(void) *) gen_arru8_0053c644);
    GT_STORE_P(gen_ptr_0053c634 , (GT_PTR32(void) *) gen_arru8_0053c634);
    FUN_002d4c18(gen_arru8_0053c644, GT_LOAD_P(void, gen_ptr_0053c62c), gen_data_0053c630, 0x1a8);
    gen_data_0053c628 = 1;
  }
  return (u8) (word);
}
