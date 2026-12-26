/* GT PSP EBOOT 0x000da3f0 - leaf helper */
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

u32 r2_rem_000da3f0_op(GenObj_rem_arg0_20bfc1 *value, s32 value2)
{
  GenFrame_000da3f0 frame;
  s32 state;
  s32 state2;
  GenObj_rem_000da3f0_ptr *entry;
  u32 result;
  GenObj_rem_000da3f0_ptr2 *entry2;
  u32 result2;
  result = 0;
  state = gen_callee_af3c56_000da24c(value, 0, 0);
  if (state != 0)
  {
    entry2 = ((void *) GT_LOAD_P(GenObj_rem_000da3f0_ptr2, value->f_c0)) + (value2 * 0x2f8);
    if (entry2->f_4 == 1)
    {
      state = entry2->f_1c;
      result2 = entry2->f_c;
      result = gen_callee_8f9bdc_000f4d58(value->f_14c, value2);
      state2 = gen_callee_fcbd99_000d60bc(value);
      if (state2 == 0)
      {
        entry = GT_LOAD_P(GenObj_rem_000da3f0_ptr, value->f_134);
      }
      else
      {
        GT_LOAD_FN(GenVfn_000da3f0_1, GT_LOAD_P(GenVt_000da3f0_obj1, ((GenObj_rem_000da3f0_obj1 *) GT_LOAD_P(GenObj_rem_000da3f0_ptr, value->f_148))->f_0)->f_40)(GT_LOAD_P(GenObj_rem_000da3f0_ptr, value->f_148), value2, state != 0, result);
        entry = GT_LOAD_P(GenObj_rem_000da3f0_ptr, value->f_134);
      }
      if (entry != 0)
      {
        GT_LOAD_FN(GenVfn_000da3f0_3, GT_LOAD_P(GenVt_000da3f0_ptr, entry->f_0)->f_14)(entry, value2, state != 0, result2, result);
      }
      entry = GT_LOAD_P(GenObj_rem_000da3f0_ptr, value->f_5cc);
      if (entry != 0)
      {
        GT_LOAD_FN(GenVfn_000da3f0_2, GT_LOAD_P(GenVt_000da3f0_ptr, entry->f_0)->f_18)(entry, value2);
      }
      state = gen_callee_e3caa3_000e45e8(entry2);
      entry = GT_LOAD_P(GenObj_rem_000da3f0_ptr, value->f_148);
      if (state != 0)
      {
        GT_LOAD_FN(GenVfn_000da3f0_2, GT_LOAD_P(GenVt_000da3f0_ptr, entry->f_0)->f_38)(entry, value2);
        entry = GT_LOAD_P(GenObj_rem_000da3f0_ptr, value->f_148);
      }
      GT_LOAD_FN(GenVfn_000da3f0_2, GT_LOAD_P(GenVt_000da3f0_ptr, entry->f_0)->f_28)(entry, value2);
      GT_LOAD_FN(GenVfn_000da3f0_2, GT_LOAD_P(GenVt_000da3f0_obj2, ((GenObj_rem_000da3f0_obj2 *) GT_LOAD_P(void, value->f_14c_ptr))->f_0)->f_c)(GT_LOAD_P(void, value->f_14c_ptr), value2);
      gen_callee_21f2e7_000e42ac(entry2);
      if (GT_LOAD_FN(GenVfn_000da3f0_4, value->f_11c) != 0)
      {
        frame.f_30 = entry2->f_0;
        frame.f_28 = value->f_128;
        frame.f_2c = entry2->f_1c;
        frame.f_24 = entry2->f_c;
        GT_LOAD_FN(GenVfn_000da3f0_4, value->f_11c)(value2, &frame.f_30);
      }
      gen_callee_d053d4_000d73cc(value, value2);
      if ((value->f_640 != 0) && (entry2->f_1c == 0))
      {
        gen_callee_835768_000e06bc(GT_LOAD_P(void, value->f_640_ptr), value2);
      }
      gen_callee_67dba8_000e4a84(entry2, 0);
      gen_callee_282a49_000e3f1c(entry2);
      gen_callee_1e6b8a_000d8180(value->f_130, value2, 0, 0xffffffff);
      result = 1;
    }
    gen_callee_c7c5f8_000d5bbc(value, 0, 0);
  }
  return result;
}
