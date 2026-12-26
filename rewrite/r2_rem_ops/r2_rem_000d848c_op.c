/* GT PSP EBOOT 0x000d848c - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

void r2_rem_000d848c_op(GenObj_rem_arg0_e0f65f *value)
{
  u32 result;
  u32 result2;
  GenObj_rem_000d848c_ptr *entry;
  GenObj_rem_000d848c_ptr2 *entry2;
  GenObj_rem_000d848c_ptr3 *entry3;
  GenObj_rem_000d848c_tmp3 *entry4;
  s32 offset;
  GenFp_000d848c_ptr4 word;
  result = gen_callee_92e24c_000fa518(GT_LOAD_P(s32, value->f_14));
  result2 = gen_callee_7f1e9f_000d1eac(((void *) value) + 4);
  if (value->f_5d4 != 0)
  {
    if (value->f_5d0 == 0)
    {
      entry2 = GT_LOAD_P(GenObj_rem_000d848c_ptr2, value->f_148);
      goto label_1;
    }
    gen_callee_c358ff_fix6ad6ee_000f5f00(value->f_5d4);
    gen_callee_d376ab_003003d8(GT_LOAD_P(void, value->f_5d0_ptr));
    value->f_5dc = result;
    value->f_5e4 = result;
    gen_callee_5c3eb3_002ffa1c(GT_LOAD_P(void, value->f_5d0_ptr), ((void *) value) + 0x5d8);
    gen_callee_5c3eb3_002ffa1c(GT_LOAD_P(void, value->f_5d0_ptr), ((void *) value) + 0x5e0);
    gen_callee_07a4e9_002ffa2c(GT_LOAD_P(void, value->f_5d0_ptr), 1);
  }
  entry2 = GT_LOAD_P(GenObj_rem_000d848c_ptr2, value->f_148);
  label_1:
  GT_LOAD_FN(GenVfn_000d848c_1, GT_LOAD_P(GenVt_000d848c_ptr2, entry2->f_0)->f_68)(entry2, result, result2);

  entry2 = GT_LOAD_P(GenObj_rem_000d848c_ptr2, value->f_14c);
  if (entry2 != 0)
  {
    GT_LOAD_FN(GenVfn_000d848c_2, GT_LOAD_P(GenVt_000d848c_ptr2, entry2->f_0)->f_14)(entry2, result, value->f_18, result2);
  }
  entry2 = GT_LOAD_P(GenObj_rem_000d848c_ptr2, value->f_5cc);
  if (entry2 != 0)
  {
    GT_LOAD_FN(GenVfn_000d848c_2, GT_LOAD_P(GenVt_000d848c_ptr2, entry2->f_0)->f_c)(entry2, result, value->f_18, result2);
  }
  if (value->f_154 != 0)
  {
    gen_callee_c89d4d_000f0a84(GT_LOAD_P(void, value->f_154_ptr), result2);
  }
  gen_callee_454700_000d81b8(value, 3);
  gen_callee_12a435_000cde14(value->f_618);
  gen_callee_64bca5_000cde80(value->f_618);
  entry2 = GT_LOAD_P(GenObj_rem_000d848c_ptr2, value->f_5c8);
  if (entry2 == 0)
  {
    entry4 = GT_LOAD_P(GenObj_rem_000d848c_tmp3, value->f_594);
  }
  else
  {
    word = GT_LOAD_FN(GenFp_000d848c_ptr4, GT_LOAD_P(GenVt_000d848c_ptr2, entry2->f_0)->f_34);
    result = gen_callee_770b01_000fa6a0(GT_LOAD_P(s32, value->f_14));
    result2 = gen_callee_f51d7f_000fa3a4(GT_LOAD_P(s32, value->f_14));
    (*word)(entry2, result, result2);
    entry4 = GT_LOAD_P(GenObj_rem_000d848c_tmp3, value->f_594);
  }
  if (entry4 == 0)
  {
    entry4 = (void *) GT_LOAD_P(GenObj_rem_000d848c_ptr, value->f_640);
  }
  else
  {
    result = gen_callee_770b01_000fa6a0(GT_LOAD_P(s32, value->f_14));
    gen_callee_db8f39_000e3688(entry4, result, value->f_590);
    entry4 = (void *) GT_LOAD_P(GenObj_rem_000d848c_ptr, value->f_640);
  }
  offset = 0;
  if (entry4 == 0)
  {
    GT_LOAD_P(GenObj_rem_000d848c_tmp3, value->f_130)->f_a = GT_LOAD_P(GenObj_rem_000d848c_tmp3, value->f_130)->f_4;
    entry4 = GT_LOAD_P(GenObj_rem_000d848c_tmp3, value->f_130);
  }
  else
  {
    gen_callee_abfee9_000e1c88(entry4, value->f_5be);
    for (; ((s32) (__INTPTR_TYPE__) offset) < ((s32) (__INTPTR_TYPE__) (gen_callee_7de2b6_000d5f80(value))); offset = offset + 1)
    {
      entry = gen_callee_d9bd0f_000e0c08(GT_LOAD_P(GenObj_rem_000d848c_ptr, value->f_640), offset);
      entry->f_8 = 0;
      result = 0x481907ff;
      entry->f_0 = (s16) offset;
      { u32 k = 0;
      entry->f_2 = 0xffff;
      entry->f_4 = 0;
      entry->f_c = 0;
      entry->f_e = 0;
      if (value->f_27 != '\0')
      {
        result = 0;
      }
      entry->f_8 = result;
      result = value->f_84;
      entry->f_78 = value->f_80;
      entry->f_7c = result;
      entry3 = (void *) entry;
      do
      {
        result = 0x481907ff;
        k = k + 1;
        if (value->f_27 != '\0')
        {
          result = 0;
        }
        entry->f_10 = result;
        entry = (void *) (&entry->f_4);
        entry3->f_50 = 0;
        entry3 = ((void *) entry3) + 2;
      }
      while (k != 0x10); }
    }

    entry4 = GT_LOAD_P(GenObj_rem_000d848c_tmp3, value->f_130);
  }
  entry4->f_f = 0;
  entry4 = GT_LOAD_P(GenObj_rem_000d848c_tmp3, value->f_130);
  entry4->f_38 = 0;
  entry4->f_3c = 0;
  entry4 = GT_LOAD_P(GenObj_rem_000d848c_tmp3, value->f_130);
  entry4->f_40 = 0;
  entry4->f_44 = 0;
  value->f_1e = 1;
  value->f_b0 = 0;
  gen_callee_ddf0fb_000d38d8(value, 1);
  value->f_5be = 0;
  return;
}
