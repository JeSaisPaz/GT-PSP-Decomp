/* GT PSP EBOOT 0x000e0ef8 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

u32 r2_rem_000e0ef8_op(GenObj_rem_arg0_695c26 *object, void *value2, GenObj_rem_arg2_339ee9 *value3)
{
  void *handle;
  GenObj_rem_000e0ef8_tmp2 *entry;
  u32 result;
  GenObj_rem_000e0ef8_ptr *entry2;
  GenFp_000e0ef8_ptr2 word;
  void *handle2;
  s32 state;
  u32 ret_val;
  handle2 = GT_LOAD_P(void, GT_LOAD_P(GenObj_rem_000e0ef8_tmp2, object->f_0)->f_a8);
  handle = gen_callee_0a94da_000d1df8(value2);
  gen_callee_f0353a_00304dec(handle2, handle);
  if (value3 != 0)
  {
    gen_callee_103aaf_00304f1c(handle2, value3->f_84);
    gen_callee_d7519f_00304eb4(handle2, value3->f_80);
    gen_callee_4f2ffb_003050a8(handle2, 0, value3->f_7c);
  }
  state = gen_callee_2abdf4_003049f8(handle2);
  if ((state == 0) && (value3 != 0))
  {
    gen_callee_bc2b2c_000e93f4(GT_LOAD_P(GenObj_rem_000e0ef8_tmp2, object->f_0), value3);
    if (GT_LOAD_P(GenObj_rem_000e0ef8_ptr, object->f_4) != 0)
    {
      gen_callee_bc2b2c_000e93f4(GT_LOAD_P(GenObj_rem_000e0ef8_ptr, object->f_4), value3);
    }
  }
  handle = gen_callee_bdb3e6_0030579c();
  gen_callee_5dc352_00305a7c(handle);
  gen_callee_f69ab8_000e8ac8(GT_LOAD_P(GenObj_rem_000e0ef8_tmp2, object->f_0));
  if (GT_LOAD_P(GenObj_rem_000e0ef8_ptr, object->f_4) == 0)
  {
    entry2 = (void *) GT_LOAD_P(GenObj_rem_000e0ef8_tmp2, object->f_0);
  }
  else
  {
    gen_callee_27a666_000e8ac8();
    entry2 = (void *) GT_LOAD_P(GenObj_rem_000e0ef8_tmp2, object->f_0);
  }
  word = GT_LOAD_FN(GenFp_000e0ef8_ptr2, GT_LOAD_P(GenVt_000e0ef8_ptr, entry2->f_0)->f_24);
  handle = gen_callee_33580e_00304a94(handle2);
  result = gen_callee_252c24_000d0808();
  state = (*word)(entry2, handle, result);
  ret_val = 0;
  if (state != 0)
  {
    entry2 = GT_LOAD_P(GenObj_rem_000e0ef8_ptr, object->f_4);
    if (entry2 != 0)
    {
      word = GT_LOAD_FN(GenFp_000e0ef8_ptr2, GT_LOAD_P(GenVt_000e0ef8_ptr, entry2->f_0)->f_24);
      handle = gen_callee_33580e_00304a94(handle2);
      result = gen_callee_252c24_000d0808();
      state = (*word)(entry2, handle, result);
      if (state == 0)
      {
        return 0;
      }
    }
    handle = gen_callee_780b2b_00304ac0(handle2);
    gen_callee_c21ea0_000d1028(value2, handle);
    state = GT_LOAD_FN(GenVfn_000e0ef8_1, GT_LOAD_P(GenVt_000e0ef8_obj1, ((GenObj_rem_000e0ef8_obj1 *) ((void *) GT_LOAD_P(GenObj_rem_000e0ef8_tmp2, object->f_0)))->f_0)->f_28)((void *) GT_LOAD_P(GenObj_rem_000e0ef8_tmp2, object->f_0), 1);
    ret_val = 0;
    if (state != 0)
    {
      entry2 = GT_LOAD_P(GenObj_rem_000e0ef8_ptr, object->f_4);
      if (entry2 == 0)
      {
        entry = GT_LOAD_P(GenObj_rem_000e0ef8_tmp2, object->f_0);
      }
      else
      {
        entry = (void *) GT_LOAD_FN(GenVfn_000e0ef8_2, GT_LOAD_P(GenVt_000e0ef8_ptr, entry2->f_0)->f_28)(entry2, 0);
        if (entry == 0)
        {
          return 0;
        }
        entry = GT_LOAD_P(GenObj_rem_000e0ef8_tmp2, object->f_0);
      }
      entry->f_530 = 1;
      if (GT_LOAD_P(GenObj_rem_000e0ef8_ptr, object->f_4) != 0)
      {
        GT_LOAD_P(GenObj_rem_000e0ef8_ptr, object->f_4)->f_530 = 1;
      }
      gen_callee_d94448_00304d84(handle2, 1);
      gen_callee_1a94da_003049dc(handle2);
      ret_val = 1;
    }
  }
  return ret_val;
}
