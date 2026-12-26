/* GT PSP EBOOT 0x002d50ac - leaf helper */
#include "p2r9g_b11_00.h"
u32 fn_sgxsys_002d50ac(u32 value)
{
  void *aux_ptr;
  LocalView_p2r9g_b11_00_002d50ac_ptr *object_ptr;
  u32 result;
  s32 offset;
  s8 *call_ptr;
  void *cursor;
  void *scan_ptr;
  if (gen_data_0053c5d0 != 0)
  {
    if ((gen_data_004dbb3c & 1) == 0)
    {
      return 0;
    }
    fn_str_s_s_d_s_002d43b8(GT_LOAD_P(void, gen_ptr_004dbb40), gen_str_0048c85c, 0x266, gen_str_0048c8bc);
    return 0;
  }
  if ((gen_data_004dbb3c & 4) != 0)
  {
    FUN_002d4464(gen_str_0048c8d8);
  }
  gen_data_0053c5d4 = 0;
  gen_data_0053c5d8 = 0;
  gen_data_0053c5dc = 0;
  gen_data_0053c5e0 = 0;
  gen_data_0053c5e4 = 0;
  GT_STORE_P(gen_ptr_0053c5e8 , 0);
  GT_STORE_P(gen_ptr_0053c5ec , 0);
  gen_data_0053c5f0 = 0;
  GT_STORE_P(gen_ptr_0053c5f4 , 0);
  GT_STORE_P(gen_ptr_0053c5f8 , 0);
  gen_data_0053c5d0 = 0;
  GT_STORE_P(gen_ptr_0053c5f4 , (void *) FUN_002e7850(gen_str_0048c8fc));
  if ((GT_LOAD_P(void, gen_ptr_0053c5f4) == 0) || ((GT_STORE_P(gen_ptr_0053c5f8 , (void *) FUN_002e7850(gen_str_0048c90c)), GT_LOAD_P(void, gen_ptr_0053c5f8) == 0)))
  {
    if ((gen_data_004dbb3c & 1) == 0)
      goto label_1;
    call_ptr = (void *) gen_str_0048c91c;
    result = 0x273;
  }
  else
  {
    gen_data_0053c5d8 = FUN_002e7954();
    gen_data_0053c5f0 = 0x2000;
    gen_data_0053c5e4 = 0xffffffff;
    FUN_002d4960(value, gen_str_0048c934, gen_arru32_0053c5dc, 0);
    FUN_002d4960(value, gen_str_0048c944, gen_arru32_0053c5ec, 0x20);
    cursor = (void *) fn_sgxsys_002d44b4((((s32) ((__INTPTR_TYPE__) GT_LOAD_P(void, gen_ptr_0053c5ec))) * 0x20) + 0x20, 1);
    scan_ptr = cursor + 0x20;
    if (cursor != 0)
    {
      offset = 0;
      GT_STORE_P(gen_ptr_0053c5e8 , cursor);
      do
      {
        cursor = (void *) ((__INTPTR_TYPE__) (offset * 0x10));
        offset = offset + 1;
        object_ptr = ((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(void, gen_ptr_0053c5e8))) + cursor;
        GT_STORE_P(object_ptr->ptr_0 , (void *) scan_ptr);
        cursor = GT_LOAD_P(void, gen_ptr_0053c5ec);
        object_ptr->s32_c = 0;
        scan_ptr = scan_ptr + (((s32) ((__INTPTR_TYPE__) cursor)) * 0x10);
        object_ptr->s32_4 = 0;
        object_ptr->s32_8 = 0;
      }
      while (offset < 2);
      cursor = (void *) fn_sgxpsp_002e6d38(value);
      if ((((cursor != 0) && ((cursor = (void *) fn_str_sgx_bmg_nslot_002d5f10(value), cursor != 0))) && ((cursor = (void *) fn_str_sgx_res_nslot_002d73e8(value), cursor != 0))) && (((cursor = (void *) fn_str_sgx_onwave_exp_002e2620(value), (cursor != 0) && ((cursor = (void *) fn_str_sgx_seq_nslot_002ded38(value), cursor != 0)))) && ((cursor = (void *) fn_str_sgx_snd_nslot_002d9e30(value), (cursor != 0) && ((cursor = (void *) fn_str_debug_flag_002e5f98(value), cursor != 0))))))
      {
        fn_sgxsys_002d57d8(1);
        gen_data_0053c5d0 = 1;
        if ((gen_data_004dbb3c & 4) != 0)
        {
          FUN_70d5_002d4464(gen_str_0048c978, gen_data_0053c5e0);
        }
        if ((gen_data_004dbb3c & 4) == 0)
        {
          return 1;
        }
        FUN_002d4464(gen_str_0048c954);
        return 1;
      }
      goto label_1;
    }
    if ((gen_data_004dbb3c & 1) == 0)
      goto label_1;
    call_ptr = (void *) gen_str_0048c98c;
    result = 0x284;
  }
  fn_str_s_s_d_s_002d43b8(GT_LOAD_P(void, gen_ptr_004dbb40), gen_str_0048c85c, result, call_ptr);
  label_1:
  FUN_002e60a4();

  FUN_002d9f3c();
  FUN_002deeb4();
  FUN_002e287c();
  FUN_002d74bc();
  FUN_002d5ff0();
  FUN_002e73bc();
  if (GT_LOAD_P(void, gen_ptr_0053c5f8) != 0)
  {
    FUN_002e78c8((s32) gt_u32_from_ptr(GT_LOAD_P(void, gen_ptr_0053c5f8)));
  }
  if (GT_LOAD_P(void, gen_ptr_0053c5f4) != 0)
  {
    FUN_002e78c8((s32) gt_u32_from_ptr(GT_LOAD_P(void, gen_ptr_0053c5f4)));
  }
  if (GT_LOAD_P(void, gen_ptr_0053c5e8) != 0)
  {
    FUN_002d45c8((s32) gt_u32_from_ptr(GT_LOAD_P(void, gen_ptr_0053c5e8)));
  }
  return 0;
}
