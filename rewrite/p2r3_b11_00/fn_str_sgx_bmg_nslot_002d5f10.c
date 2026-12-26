/* GT PSP EBOOT 0x002d5f10 - leaf helper */
#include "p2r3_b11_00.h"
u32 fn_str_sgx_bmg_nslot_002d5f10(u32 value)
{
  u8 word;
  gen_data_0053c5fc = 0;
  GT_STORE_P(gen_ptr_0053c600 , 0);
  GT_STORE_P(gen_ptr_0053c604 , 0);
  gen_data_0053c608 = 0;
  gen_data_0053c60c = 0;
  GT_STORE_P(gen_ptr_0053c610 , 0);
  GT_STORE_P(gen_ptr_0053c614 , 0);
  gen_data_0053c618 = 0;
  gen_data_0053c61c = 0;
  GT_STORE_P(gen_ptr_0053c620 , 0);
  gen_data_0053c624 = 0;
  FUN_002d4960(value, gen_str_0048cb90, gen_arru32_0053c624, 0x20);
  GT_STORE_P(gen_ptr_0053c620 , (GT_PTR32(void) *) fn_sgxsys_35d9_002d44b4(gen_data_0053c624 * 0x58, 1));
  word = GT_LOAD_P(void, gen_ptr_0053c620) != 0;
  if (word)
  {
    gen_data_0053c60c = 0;
    gen_data_0053c618 = 0xffffffff;
    GT_STORE_P(gen_ptr_0053c604 , (GT_PTR32(void) *) gen_arru8_0053c600);
    gen_data_0053c608 = 0xffffffff;
    GT_STORE_P(gen_ptr_0053c614 , (GT_PTR32(void) *) gen_arru8_0053c610);
    gen_data_0053c61c = 0;
    GT_STORE_P(gen_ptr_0053c600 , (GT_PTR32(void) *) gen_arru8_0053c600);
    GT_STORE_P(gen_ptr_0053c610 , (GT_PTR32(void) *) gen_arru8_0053c610);
    FUN_002d4c18(gen_arru8_0053c610, GT_LOAD_P(void, gen_ptr_0053c620), gen_data_0053c624, 0x58);
    gen_data_0053c5fc = 1;
  }
  return (u8) (word);
}
