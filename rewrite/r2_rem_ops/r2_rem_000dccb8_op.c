/* GT PSP EBOOT 0x000dccb8 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void r2_rem_000dccb8_op(GenObj_rem_arg0_dc4810 *value)
{
  u16 word;
  u8 result;
  u8 result2;
  u16 result3;
  GenObj_rem_000dccb8_tmp *entry;
  void *handle;
  s32 result4;
  void *handle2;
  u32 offset;
  GenObj_rem_000dccb8_ptr *entry2;
  u32 state;
  void *handle3;
  GenFp_000dccb8_ptr2 word2;
  GenVfn_000dccb8_2 word2b;
  void *handle4;
  u64 result5;
  u8 *handle5;
  s32 sv;
  u32 idx2;
  handle5 = gen_callee_fcf688_000d60bc(value);
  if (handle5 == 0)
  {
    if (value->f_5c1 == '\0')
    {
      entry = GT_LOAD_P(GenObj_rem_000dccb8_tmp, value->f_130);
    }
    else
    {
      handle5 = gen_callee_5cd548_000d60b4(value);
      if (handle5 == 0)
      {
        return;
      }
      entry = GT_LOAD_P(GenObj_rem_000dccb8_tmp, value->f_130);
    }
    if ((entry->f_28 != 0) || (entry->f_2c != 0))
    {
      result5 = gen_callee_7c902f_000d5c70(value);
      state = (u32) (((u64) result5) >> 0x20);
      offset = GT_LOAD_P(GenObj_rem_000dccb8_tmp, value->f_130)->f_2c_u32;
      if ((state < offset) || ((offset == state) && (((u32) result5) < GT_LOAD_P(GenObj_rem_000dccb8_tmp, value->f_130)->f_28_u32)))
      {
        gen_data_004e5c34 = gen_data_004e5c34 + 1;
        return;
      }
    }
    gen_callee_685c55_000d78dc(value);
    gen_callee_dff774_000dcc50(value);
    handle4 = ((void *) value) + 4;
    gen_callee_f689cb_002ffa48(GT_LOAD_P(u32, value->f_5d0));
    gen_data_004e5c34 = 0;
    value->f_38 = 0;
    value->f_3c = 0;
    gen_callee_bfaa41_000cdf14(GT_LOAD_P(u8, value->f_618));
    result5 = gen_callee_7c902f_000d5c70(value);
    value->f_b8 = result5;
    value->f_2c = 0xffffffff;
    value->f_45 = 0;
    value->f_50 = 0;
    value->f_26 = 0;
    gen_callee_454700_000d81b8(value, 0);
    value->f_1f = 0;
    value->f_5b9 = 0;
    handle = gen_callee_7173b4_000d0c6c(handle4);
    gen_callee_955c12_000f9974(handle);
    GT_LOAD_FN(GenVfn_000dccb8_1, GT_LOAD_P(GenVt_000dccb8_obj1, ((GenObj_rem_000dccb8_obj1 *) GT_LOAD_P(GenObj_rem_000dccb8_ptr, value->f_148))->f_0)->f_34)(((GenObj_rem_000dccb8_obj1 *) GT_LOAD_P(GenObj_rem_000dccb8_ptr, value->f_148)));
    handle5 = gen_callee_bf28dd_000d22fc(handle4);
    if (handle5 == ((void *) 2))
    {
      handle3 = GT_LOAD_P(s32, value->f_14);
      handle = gen_callee_7173b4_000d0c6c(handle4);
      gen_callee_1e3d30_000fa528(handle3, handle);
      entry2 = GT_LOAD_P(GenObj_rem_000dccb8_ptr, value->f_5c8);
      if (entry2 != 0)
      {
        word2 = GT_LOAD_FN(GenFp_000dccb8_ptr2, GT_LOAD_P(GenVt_000dccb8_ptr, entry2->f_0)->f_34);
        handle = gen_callee_0ef5f1_000fa6a0(GT_LOAD_P(s32, value->f_14));
        handle3 = gen_callee_43a379_000fa3a4(GT_LOAD_P(s32, value->f_14));
        (*word2)(entry2, handle, handle3);
      }
      handle = gen_callee_7c4fcb_000d64b0(value);
      sv = gen_callee_s_000f99d0(handle);
      if (sv < 1)
      {
        entry = (void *) GT_LOAD_P(void, value->f_628_ptr);
      }
      else
      {
        handle5 = gen_callee_205db1_000d0c50(handle4);
        if (handle5 == 0)
        {
          gen_callee_9a1d54_000d1a14(handle4, 9);
          entry = (void *) GT_LOAD_P(void, value->f_628_ptr);
        }
        else
        {
          entry = (void *) GT_LOAD_P(void, value->f_628_ptr);
        }
      }
    }
    else
    {
      entry = (void *) GT_LOAD_P(void, value->f_628_ptr);
    }
    if (entry == 0)
    {
      handle = gen_callee_f2c458_000c6548();
      gen_callee_8fd8a5_000c57a4(handle, 0, 0);
      entry2 = GT_LOAD_P(GenObj_rem_000dccb8_ptr, value->f_14c);
    }
    else
    {
      gen_callee_2846ba_000caf38(entry, 0);
      handle = gen_callee_205db1_000d0c50(handle4);
      gen_callee_116356_000caf50(value->f_628, handle);
      gen_callee_b8c9d5_000caf58(value->f_628, handle);
      handle5 = gen_callee_5dac32_000caf48(value->f_628);
      if (handle5 == 0)
      {
        handle = gen_callee_f2c458_000c6548();
        gen_callee_8fd8a5_000c57a4(handle, 0, 1);
      }
      else
      {
        handle = gen_callee_f2c458_000c6548();
        gen_callee_8fd8a5_000c57a4(handle, 0, 0);
      }
      gen_callee_36a7d3_000cbdc8(GT_LOAD_P(void, value->f_628_ptr));
      entry2 = GT_LOAD_P(GenObj_rem_000dccb8_ptr, value->f_14c);
    }
    GT_LOAD_FN(GenVfn_000dccb8_4, GT_LOAD_P(GenVt_000dccb8_ptr, entry2->f_0)->f_30)(entry2, 0);
    if (GT_LOAD_P(GenObj_rem_000dccb8_ptr, value->f_134) != 0)
    {
      GT_LOAD_FN(GenVfn_000dccb8_1, GT_LOAD_P(GenVt_000dccb8_obj2, ((GenObj_rem_000dccb8_obj2 *) GT_LOAD_P(GenObj_rem_000dccb8_ptr, value->f_134))->f_0)->f_2c)(((GenObj_rem_000dccb8_obj2 *) GT_LOAD_P(GenObj_rem_000dccb8_ptr, value->f_134)));
    }
    gen_callee_73aa0c_000dca58(value);
    entry2 = GT_LOAD_P(GenObj_rem_000dccb8_ptr, value->f_148);
    word2b = GT_LOAD_FN(GenVfn_000dccb8_2, GT_LOAD_P(GenVt_000dccb8_ptr, entry2->f_0)->f_54);
    result = gen_callee_b0df95_000d0dd4(handle4);
    (*word2b)(entry2, result ^ 1);
    handle5 = gen_callee_baf16c_000d2358(handle4);
    if (handle5 == ((void *) 7))
    {
      GT_LOAD_FN(GenVfn_000dccb8_2, GT_LOAD_P(GenVt_000dccb8_obj1, ((GenObj_rem_000dccb8_obj1 *) GT_LOAD_P(GenObj_rem_000dccb8_ptr, value->f_148))->f_0)->f_54)(GT_LOAD_P(GenObj_rem_000dccb8_ptr, value->f_148), 0);
      GT_LOAD_FN(GenVfn_000dccb8_2, GT_LOAD_P(GenVt_000dccb8_obj1, ((GenObj_rem_000dccb8_obj1 *) GT_LOAD_P(GenObj_rem_000dccb8_ptr, value->f_148))->f_0)->f_5c)(GT_LOAD_P(GenObj_rem_000dccb8_ptr, value->f_148), 0);
    }
    entry = (void *) value;
    idx2 = 0;
    while (1)
    {
      result4 = gen_callee_7de2b6_000d5f80(value);
      if (((u32) result4) <= idx2)
        break;
      result2 = gen_callee_u_000d0d14(handle4, idx2);
      entry->f_78 = result2;
      entry = ((void *) entry) + 1;
      idx2 = idx2 + 1U;
    }

    gen_callee_45e9bb_000d97d8(value);
    GT_LOAD_FN(GenVfn_000dccb8_1, GT_LOAD_P(GenVt_000dccb8_obj3, ((GenObj_rem_000dccb8_obj3 *) GT_LOAD_P(GenObj_rem_000dccb8_ptr, value->f_14c))->f_0)->f_10)(((GenObj_rem_000dccb8_obj3 *) GT_LOAD_P(GenObj_rem_000dccb8_ptr, value->f_14c)));
    if (value->f_154 == 0)
    {
      entry = GT_LOAD_P(GenObj_rem_000dccb8_tmp, value->f_5cc);
    }
    else
    {
      gen_callee_0eeed0_fix7c5785_000f0a90(value->f_154);
      entry = GT_LOAD_P(GenObj_rem_000dccb8_tmp, value->f_5cc);
    }
    if (entry == 0)
    {
      entry2 = GT_LOAD_P(GenObj_rem_000dccb8_ptr, value->f_134);
    }
    else
    {
      handle2 = gen_callee_fcd66c_000d0c9c(handle4);
      entry = 0;
      handle = 0;
      if (handle2 != 0)
      {
        handle2 = gen_callee_c83966_000d0df0(handle4);
        handle5 = (u8 *) 1;
        if (handle2 != 0)
        {
          entry = handle2;
        }
        handle = gen_callee_0e5956_000d0ff0(handle4);
      }
      GT_LOAD_FN(GenVfn_000dccb8_3, GT_LOAD_P(GenVt_000dccb8_obj4, ((GenObj_rem_000dccb8_obj4 *) GT_LOAD_P(GenObj_rem_000dccb8_tmp, value->f_5cc))->f_0)->f_1c)(GT_LOAD_P(GenObj_rem_000dccb8_tmp, value->f_5cc), entry, handle);
      entry2 = GT_LOAD_P(GenObj_rem_000dccb8_ptr, value->f_134);
    }
    if (entry2 == 0)
    {
      entry = GT_LOAD_P(GenObj_rem_000dccb8_tmp, value->f_130);
    }
    else
    {
      GT_LOAD_FN(GenVfn_000dccb8_4, GT_LOAD_P(GenVt_000dccb8_ptr, entry2->f_0)->f_30)(entry2, handle4);
      entry = GT_LOAD_P(GenObj_rem_000dccb8_tmp, value->f_130);
    }
    word = entry->f_a;
    if (gen_callee_7de2b6_000d5f80(value) < ((u32) word))
    {
      handle5 = gen_callee_bf28dd_000d22fc(handle4);
      if (handle5 == 0)
      {
        entry = GT_LOAD_P(GenObj_rem_000dccb8_tmp, value->f_130);
        result3 = gen_callee_2b338b_000d6a8c(value);
        entry->f_a = result3;
      }
      else
      {
        GT_LOAD_P(GenObj_rem_000dccb8_tmp, value->f_130)->f_a = 1;
      }
    }
    handle5 = gen_callee_0eafd4_000d0bfc(handle4);
    if ((handle5 == 0) || ((gen_callee_47bf1e_000d3794(value, 0xffffffff), value->f_640 == 0)))
    {
      gen_callee_118351_000d614c(value);
    }
    else
    {
      gen_callee_b58fac_000d60cc(value, 0, 0xffffffff, 0xffffffff);
    }
    gen_callee_55ddcb_000d376c(value, 0);
    value->f_24 = 1;
    handle5 = gen_callee_bf28dd_000d22fc(handle4);
    value->f_27 = handle5 != ((void *) 2);
    if (value->f_630 != 0)
    {
      gen_callee_ff4d99_fixc50656_000e3abc(value->f_630);
    }
    entry = (void *) GT_LOAD_P(void, value->f_640_ptr);
    if (entry == 0)
    {
      entry = GT_LOAD_P(GenObj_rem_000dccb8_tmp, value->f_130);
    }
    else
    {
      handle = gen_callee_0a94da_000d1df8(handle4);
      gen_callee_5a3067_000e0360(entry, 0xd, handle, 0);
      handle3 = (void *) GT_LOAD_P(void, value->f_640_ptr);
      handle = gen_callee_bf28dd_000d22fc(handle4);
      gen_callee_5a3067_000e0360(handle3, 0x12, handle, 0);
      handle3 = (void *) GT_LOAD_P(void, value->f_640_ptr);
      handle = gen_callee_70018c_000d0dd4(handle4);
      gen_callee_5a3067_000e0360(handle3, 0x14, handle, 0);
      handle = (void *) GT_LOAD_P(void, value->f_640_ptr);
      sv = (s32) gen_callee_280018_000d6160(value);
      gen_callee_d9b6c_000e0360(handle, 0x16, (u32) sv, (u32) (sv >> 31));
      handle = (void *) GT_LOAD_P(void, value->f_640_ptr);
      sv = (s32) gen_callee_d3e426_000d6168(value);
      gen_callee_d9b6c_000e0360(handle, 0xc, (u32) sv, (u32) (sv >> 31));
      gen_callee_df2a5b_fix2d09b2_000e0360(GT_LOAD_P(void, value->f_640_ptr), 0x4f, GT_LOAD_P(GenObj_rem_000dccb8_tmp, value->f_130)->f_48, GT_LOAD_P(GenObj_rem_000dccb8_tmp, value->f_130)->f_4c);
      handle = (void *) GT_LOAD_P(void, value->f_640_ptr);
      offset = GT_LOAD_P(GenObj_rem_000dccb8_tmp, value->f_130)->f_30;
      handle5 = GT_LOAD_P(void, GT_LOAD_P(GenObj_rem_000dccb8_tmp, value->f_130)->f_34_ptr);
      result5 = gen_callee_7c902f_000d5c70(value);
      state = offset - ((s32) result5);
      gen_callee_a62d5f_000e0360(handle, 0x4e, state, ((void *) (((void *) handle5) - ((s32) (((u64) result5) >> 0x20)))) - ((u32) (offset < state)));
      handle5 = gen_callee_11b52e_000d5d50(value);
      if (handle5 == 0)
      {
        gen_callee_a0d194_000e2e14(GT_LOAD_P(void, value->f_640_ptr), 2);
        result = value->f_27;
      }
      else
      {
        result = value->f_27;
      }
      gen_callee_20d2b6_000e0bbc(GT_LOAD_P(void, value->f_640_ptr), result ^ 1);
      gen_callee_aa92cd_fixc97b29_000e0dd4(GT_LOAD_P(void, value->f_640_ptr), gen_func_000d8f58, value);
      gen_callee_f87dfd_000e0de8(GT_LOAD_P(void, value->f_640_ptr), gen_code_000d6fec, value);
      entry = GT_LOAD_P(GenObj_rem_000dccb8_tmp, value->f_130);
    }
    entry->f_30 = 0;
    entry->f_34 = 0;
    GT_LOAD_P(GenObj_rem_000dccb8_tmp, value->f_130)->f_13_u8 = 0;
    *((u8 *) (((void *) GT_LOAD_P(GenObj_rem_000dccb8_tmp, value->f_130)) + 0xf)) = 0;
    *((s32 *) (((void *) GT_LOAD_P(GenObj_rem_000dccb8_tmp, value->f_130)) + 0x14)) = (*((s32 *) (((void *) GT_LOAD_P(GenObj_rem_000dccb8_tmp, value->f_130)) + 0x14))) + 1;
    value->f_5c1 = 0;
    value->f_23 = 0;
    value->f_22 = 0;
  }
  return;
}
