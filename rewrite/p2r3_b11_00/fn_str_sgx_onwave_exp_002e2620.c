/* GT PSP EBOOT 0x002e2620 - leaf helper */
#include "p2r3_b11_00.h"
u32 fn_str_sgx_onwave_exp_002e2620(u32 value)
{
  s32 offset;
  u32 *aux_ptr;
  FUN_00332018(gen_arru32_0053c978, 0, 0xc0);
  FUN_002d4960(value, gen_str_0048d930, gen_arru32_0053c9a0, 0x20);
  FUN_002d4960(value, gen_str_0048d940, gen_arru32_0053c9b8, 0x40);
  FUN_002d4960(value, gen_str_0048d950, gen_arru32_0053c9d0, 0x40);
  FUN_002d4960(value, gen_str_0048d960, gen_arru32_0053ca34, 0);
  if ((gen_data_0053ca34 != 0) && ((gen_data_004dbb3c & 4) != 0))
  {
    FUN_002d4464(gen_str_0048d970);
  }
  aux_ptr = gen_arru32_0053c9d4;
  offset = 0xf;
  do
  {
    offset = offset + (-1);
    FUN_002e25fc(aux_ptr);
    aux_ptr = (u32 *) (((u8 *) aux_ptr) + 6);
  }
  while ((-1) < offset);
  GT_STORE_P(gen_ptr_0053c99c , (GT_PTR32(void) *) fn_sgxsys_35d9_002d44b4(gen_data_0053c9a0 * 0xa0, 1));
  if (GT_LOAD_P(void, gen_ptr_0053c99c) != 0)
  {
    GT_STORE_P(gen_ptr_0053c97c , (GT_PTR32(void) *) gen_arru8_0053c97c);
    gen_data_0053c988 = 0;
    GT_STORE_P(gen_ptr_0053c980 , (GT_PTR32(void) *) gen_arru8_0053c97c);
    gen_data_0053c984 = 0xffffffff;
    GT_STORE_P(gen_ptr_0053c98c , (GT_PTR32(void) *) gen_arru8_0053c98c);
    GT_STORE_P(gen_ptr_0053c990 , (GT_PTR32(void) *) gen_arru8_0053c98c);
    gen_data_0053c994 = 0xffffffff;
    gen_data_0053c998 = 0;
    FUN_002d4c18(gen_arru8_0053c98c, GT_LOAD_P(void, gen_ptr_0053c99c), gen_data_0053c9a0, 0xa0);
    GT_STORE_P(gen_ptr_0053c9b4 , (GT_PTR32(void) *) fn_sgxsys_35d9_002d44b4(gen_data_0053c9b8 * 0xb8, 1));
    if (GT_LOAD_P(void, gen_ptr_0053c9b4) != 0)
    {
      GT_STORE_P(gen_ptr_0053c9a4 , (GT_PTR32(void) *) gen_arru8_0053c9a4);
      GT_STORE_P(gen_ptr_0053c9a8 , (GT_PTR32(void) *) gen_arru8_0053c9a4);
      gen_data_0053c9ac = 0xffffffff;
      gen_data_0053c9b0 = 0;
      FUN_002d4c18(gen_arru8_0053c9a4, GT_LOAD_P(void, gen_ptr_0053c9b4), gen_data_0053c9b8, 0xb8);
      GT_STORE_P(gen_ptr_0053c9cc , (GT_PTR32(void) *) fn_sgxsys_35d9_002d44b4(gen_data_0053c9d0 * 0x28, 1));
      if (GT_LOAD_P(void, gen_ptr_0053c9cc) != 0)
      {
        GT_STORE_P(gen_ptr_0053c9bc , (GT_PTR32(void) *) gen_arru8_0053c9bc);
        gen_data_0053c9c4 = 0xffffffff;
        GT_STORE_P(gen_ptr_0053c9c0 , (GT_PTR32(void) *) gen_arru8_0053c9bc);
        gen_data_0053c9c8 = 0;
        FUN_002d4c18(gen_arru8_0053c9bc, GT_LOAD_P(void, gen_ptr_0053c9cc), gen_data_0053c9d0, 0x28);
        gen_data_0053c978 = 1;
        return 1;
      }
    }
  }
  if (GT_LOAD_P(void, gen_ptr_0053c9cc) != 0)
  {
    FUN_002d45c8((s32) gt_u32_from_ptr(GT_LOAD_P(void, gen_ptr_0053c9cc)));
  }
  if (GT_LOAD_P(void, gen_ptr_0053c9b4) != 0)
  {
    FUN_002d45c8((s32) gt_u32_from_ptr(GT_LOAD_P(void, gen_ptr_0053c9b4)));
  }
  if (GT_LOAD_P(void, gen_ptr_0053c99c) != 0)
  {
    FUN_002d45c8((s32) gt_u32_from_ptr(GT_LOAD_P(void, gen_ptr_0053c99c)));
  }
  return 0;
}
