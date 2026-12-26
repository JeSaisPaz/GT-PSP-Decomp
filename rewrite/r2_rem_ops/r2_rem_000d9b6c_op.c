/* GT PSP EBOOT 0x000d9b6c - leaf helper */
#include "r2_rem_ops.h"
#include "../include/gt_div.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void r2_rem_000d9b6c_op(GenObj_rem_arg0_abfe47 *value)
{
  GenFrame_000d9b6c frame;
  GenObj_rem_000d9b6c_tmp *entry;
  GenObj_rem_000d9b6c_tmp2 *entry2;
  GenObj_rem_000d9b6c_ptr *entptr;
  GenFp_000d9b6c_ptr2 word;
  void *handle;
  void *obj4;
  s32 off;
  s32 i;
  s32 res;
  s32 ret;
  s32 r2;
  s32 q;
  u32 result;
  u32 state;
  u64 result3;
  u64 result4;
  float fvalue;
  float fvalue2;
  entry = GT_LOAD_P(GenObj_rem_000d9b6c_tmp, value->f_130);
  entry->f_38 = 0;
  entry->f_3c = 0;
  entry = GT_LOAD_P(GenObj_rem_000d9b6c_tmp, value->f_130);
  entry->f_40 = 0;
  entry->f_44 = 0;
  gen_callee_4e3e55_000cdf60(value->f_618);
  if (value->f_628 == 0)
  {
    entry = GT_LOAD_P(GenObj_rem_000d9b6c_tmp, value->f_630);
  }
  else
  {
    gen_callee_443655_000cb0e0(value->f_628);
    entry = GT_LOAD_P(GenObj_rem_000d9b6c_tmp, value->f_630);
  }
  off = 0;
  if (entry != 0)
  {
    gen_callee_016744_000e37c0();
  }
  off = 0;
  while (1)
  {
    i = gen_callee_7e51ce_d9b6c_000d5f80(value);
    if (i <= off)
      break;
    *((u8 *) GT_LOAD_P(void, value->f_598) + off * 8) = 1;
    entry2 = (GenObj_rem_000d9b6c_tmp2 *) (void *) ((char *) GT_LOAD_P(void, value->f_c0_ptr) + off * 0x2f8);
    if (entry2->f_4 == 1)
    {
      entptr = GT_LOAD_P(GenObj_rem_000d9b6c_ptr, value->f_148);
      i = entry2->f_1c;
      word = GT_LOAD_FN(GenFp_000d9b6c_ptr2, GT_LOAD_P(GenVt_000d9b6c_ptr, entptr->f_0)->f_40);
      result = gen_callee_8f9bdc_000f4d58(value->f_14c, off);
      (*word)(entptr, off, i == 1, result);
    }
    off = off + 1;
  }
  obj4 = (void *) ((char *) value + 4);
  if (value->f_640 == 0)
    goto label_1;
  gen_callee_d9b6c_000e0360(GT_LOAD_P(void, value->f_640_ptr), 0x4f, GT_LOAD_P(GenObj_rem_000d9b6c_tmp, value->f_130)->f_48, GT_LOAD_P(GenObj_rem_000d9b6c_tmp, value->f_130)->f_4c);
  gen_callee_d9b6c_000e0360(GT_LOAD_P(void, value->f_640_ptr), 7, GT_LOAD_P(GenObj_rem_000d9b6c_tmp, value->f_130)->f_f_u8, 0);
  res = gen_callee_3d38e9_000d1df8(obj4);
  gen_callee_d9b6c_000e0360(GT_LOAD_P(void, value->f_640_ptr), 0xd, (u32) res, 0);
  res = gen_callee_4259bc_000d22fc(obj4);
  gen_callee_d9b6c_000e0360(GT_LOAD_P(void, value->f_640_ptr), 0x12, (u32) res, 0);
  res = gen_callee_cc002a_000d0dd4(obj4);
  gen_callee_d9b6c_000e0360(GT_LOAD_P(void, value->f_640_ptr), 0x14, (u32) res, 0);
  off = (s32) gen_callee_280018_000d6160(value);
  gen_callee_d9b6c_000e0360(GT_LOAD_P(void, value->f_640_ptr), 0x16, (u32) off, (u32) (off >> 31));
  off = (s32) gen_callee_d3e426_000d6168(value);
  gen_callee_d9b6c_000e0360(GT_LOAD_P(void, value->f_640_ptr), 0xc, (u32) off, (u32) (off >> 31));
  off = gen_callee_f86faf_000d6170(value, 0);
  gen_callee_d9b6c_000e0360(GT_LOAD_P(void, value->f_640_ptr), 0x13, (u32) off, (u32) (off >> 31));
  result3 = gen_callee_386ff1_d9b6c_000e03a8(GT_LOAD_P(void, value->f_640_ptr), 0, 0, 0);
  result4 = gen_callee_3cfe1d_000e2d90(GT_LOAD_P(void, value->f_640_ptr), 0xffffffff);
  state = (u32) result3 - (u32) result4;
  gen_callee_d9b6c_000e0360(GT_LOAD_P(void, value->f_640_ptr), 0x19, state,
      ((u32) ((s32) (result3 >> 32) - (s32) (result4 >> 32))) - (u32) ((u32) result3 < state));
  off = (s32) gen_callee_7de2b6_000d5f80(value);
  for (i = 0; i < off; i = i + 1)
  {
    res = gen_callee_252172_d9b6c_000d8858(value, i);
    if (res == 0)
    {
      handle = (void *) ((char *) GT_LOAD_P(void, value->f_c0_ptr) + i * 0x2f8);
      r2 = gen_callee_84a5de_d9b6c_000d61c8(value, i);
      gen_callee_d9b6c_000e0360(GT_LOAD_P(void, value->f_640_ptr), 0xe, (u32) r2, (u32) (r2 >> 31));
      r2 = gen_callee_af3819_d9b6c_000d236c(obj4, i);
      gen_callee_d9b6c_000e0360(GT_LOAD_P(void, value->f_640_ptr), 0xf, (u32) r2, (u32) (r2 >> 31));
      gen_callee_d9b6c_000e0360(GT_LOAD_P(void, value->f_640_ptr), 0x10, (u32) i, (u32) (i >> 31));
      r2 = gen_callee_9f5d0e_d9b6c_000e42e4(handle, -1);
      gen_callee_d9b6c_000e0360(GT_LOAD_P(void, value->f_640_ptr), 0x27, (u32) r2, (u32) (r2 >> 31));
      r2 = gen_callee_9f5d0e_d9b6c_000e42e4(handle, 0);
      gen_callee_d9b6c_000e0360(GT_LOAD_P(void, value->f_640_ptr), 0x28, (u32) r2, (u32) (r2 >> 31));
      r2 = gen_callee_9f5d0e_d9b6c_000e42e4(handle, 1);
      gen_callee_d9b6c_000e0360(GT_LOAD_P(void, value->f_640_ptr), 0x29, (u32) r2, (u32) (r2 >> 31));
      r2 = gen_callee_9f5d0e_d9b6c_000e42e4(handle, 2);
      gen_callee_d9b6c_000e0360(GT_LOAD_P(void, value->f_640_ptr), 0x2a, (u32) r2, (u32) (r2 >> 31));
      break;
    }
  }
  res = gen_callee_486ba1_d9b6c_000d9984(value, 0);
  if (res < 0)
  {
    label_2:
    entptr = (GenObj_rem_000d9b6c_ptr *) (void *) GT_LOAD_P(GenObj_rem_000d9b6c_tmp, value->f_5b0);
  }
  else
  {
    entptr = (GenObj_rem_000d9b6c_ptr *) (void *) ((char *) GT_LOAD_P(GenObj_rem_000d9b6c_ptr, value->f_644) + res * 0xd0);
    gen_callee_d9b6c_000e0360(GT_LOAD_P(void, value->f_640_ptr), 0x1a, (u32) entptr->f_0_s32, (u32) (entptr->f_0_s32 >> 31));
    gen_callee_d9b6c_000e0360(GT_LOAD_P(void, value->f_640_ptr), 0x1b, (u32) entptr->f_4, (u32) (entptr->f_4 >> 31));
    gen_callee_d9b6c_000e0360(GT_LOAD_P(void, value->f_640_ptr), 0x1c, (u32) entptr->f_8, (u32) (entptr->f_8 >> 31));
    gen_callee_d9b6c_000e0360(GT_LOAD_P(void, value->f_640_ptr), 0x1d, (u32) entptr->f_c, (u32) (entptr->f_c >> 31));
    gen_callee_d9b6c_000e0360(GT_LOAD_P(void, value->f_640_ptr), 0x1e, (u32) entptr->f_10, (u32) (entptr->f_10 >> 31));
    gen_callee_d9b6c_000e0360(GT_LOAD_P(void, value->f_640_ptr), 0x1f, (u32) entptr->f_14, (u32) (entptr->f_14 >> 31));
    gen_callee_d9b6c_000e0360(GT_LOAD_P(void, value->f_640_ptr), 0x21, (u32) entptr->f_18, (u32) (entptr->f_18 >> 31));
    gen_callee_d9b6c_000e0360(GT_LOAD_P(void, value->f_640_ptr), 0x22, (u32) entptr->f_1c, (u32) (entptr->f_1c >> 31));
    gen_callee_d9b6c_000e0360(GT_LOAD_P(void, value->f_640_ptr), 0x23, (u32) entptr->f_20, (u32) (entptr->f_20 >> 31));
    gen_callee_d9b6c_000e0360(GT_LOAD_P(void, value->f_640_ptr), 0x24, (u32) entptr->f_24, (u32) (entptr->f_24 >> 31));
    gen_callee_d9b6c_000e0360(GT_LOAD_P(void, value->f_640_ptr), 0x25, (u32) entptr->f_28, (u32) (entptr->f_28 >> 31));
    gen_callee_d9b6c_000e0360(GT_LOAD_P(void, value->f_640_ptr), 0x26, (u32) entptr->f_2c, (u32) (entptr->f_2c >> 31));
    gen_callee_d9b6c_000e0360(GT_LOAD_P(void, value->f_640_ptr), 0x20, (u32) res, (u32) (res >> 31));
    ret = GT_LOAD_FN(GenVfn_000d9b6c_1, GT_LOAD_P(GenVt_000d9b6c_obj1, ((GenObj_rem_000d9b6c_obj1 *) GT_LOAD_P(GenObj_rem_000d9b6c_ptr, value->f_148))->f_0)->f_7c)(GT_LOAD_P(GenObj_rem_000d9b6c_ptr, value->f_148), res, entptr);
    if (ret != 0)
    {
      gen_callee_d9b6c_000e0360(GT_LOAD_P(void, value->f_640_ptr), 0x2f,
          (u32) gt_fpu_trunc_w(GenMulF((float) entptr->f_34, 1000.0f)),
          (u32) (gt_fpu_trunc_w(GenMulF((float) entptr->f_34, 1000.0f)) >> 31));
      ret = gen_callee_948a1b_d9b6c_000e044c(GT_LOAD_P(void, value->f_640_ptr));
      if (0 < ret)
      {
        fvalue2 = 0.0f;
        fvalue = 0.0f;
        q = gt_sdiv(entptr->f_38, ret + 0xc);
        if (q != 0)
        {
          fvalue = GenMulF(GenDivF((float) ((q - entptr->f_3c) + entptr->f_40), (float) q), 10000.0f);
          fvalue2 = GenMulF(GenDivF((float) entptr->f_40, (float) q), 10000.0f);
        }
        gen_callee_d9b6c_000e0360(GT_LOAD_P(void, value->f_640_ptr), 0x30,
            (u32) gt_fpu_trunc_w(fvalue), (u32) (gt_fpu_trunc_w(fvalue) >> 31));
        gen_callee_d9b6c_000e0360(GT_LOAD_P(void, value->f_640_ptr), 0x31,
            (u32) gt_fpu_trunc_w(fvalue2), (u32) (gt_fpu_trunc_w(fvalue2) >> 31));
      }
      gen_callee_bd978d_fixf0441f_000e036c(GT_LOAD_P(void, value->f_640_ptr), 0x33,
          (void *) ((char *) entptr + 0x50));
      goto label_2;
    }
  }
  if (value->f_5b0_s32 != 0)
  {
    s32 f5b0 = value->f_5b0_s32;
    gen_callee_d9b6c_000e0360(GT_LOAD_P(void, value->f_640_ptr), 0x39, (u32) f5b0,
        (u32) (f5b0 >> 31));
  }
  gen_callee_65709b_00332018(frame.f_440, 0, 0x400);
  gen_callee_98ca68_fixc21dab_000e0168(GT_LOAD_P(void, value->f_640_ptr), frame.f_440, 0x400);
  res = gen_callee_11b52e_d9b6c_000d5d50(value);
  if (res == 0)
  {
    gen_callee_a0d194_000e2e14(GT_LOAD_P(void, value->f_640_ptr), 6);
  }
  label_1:
  gen_callee_55ddcb_000d376c(value, 1);
  gen_callee_454700_000d81b8(value, 3);
  value->f_1f = 0;
  value->f_23 = 0;
  value->f_5c1 = 1;
  if (GT_LOAD_P(void, value->f_134) != 0)
  {
    GT_LOAD_FN(GenVfn_000d9b6c_2, GT_LOAD_P(GenVt_000d9b6c_obj2, ((GenObj_rem_000d9b6c_obj2 *) GT_LOAD_P(void, value->f_134))->f_0)->f_34)(((GenObj_rem_000d9b6c_obj2 *) GT_LOAD_P(void, value->f_134)));
  }
  gen_callee_8d049d_000d8784(value, 1);
  if (value->f_5ba != '\0')
  {
    value->f_22 = 1;
  }
  return;
}
