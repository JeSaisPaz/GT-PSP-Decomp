/* GT PSP EBOOT 0x000e04bc - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

u32 r2_rem_000e04bc_op(GenObj_rem_arg0_788e41 *object, GenObj_rem_arg1_5307c1 *value2)
{
  GenObj_rem_000e04bc_tmp *entry;
  void *handle;
  u32 result;
  GenObj_rem_000e04bc_ptr *entry2;
  GenFp_000e04bc_ptr2 word;
  void *handle2;
  u8 result2;
  u32 ret_val;
  entry = (void *) GT_LOAD_FN(GenVfn_000e04bc_1, GT_LOAD_P(GenVt_000e04bc_obj1, ((GenObj_rem_000e04bc_obj1 *) ((void *) GT_LOAD_P(GenObj_rem_000e04bc_tmp, object->f_0)))->f_0)->f_34)(((GenObj_rem_000e04bc_obj1 *) ((void *) GT_LOAD_P(GenObj_rem_000e04bc_tmp, object->f_0))), value2);
  if (entry == 0)
  {
    if (((void *) GT_LOAD_P(GenObj_rem_000e04bc_ptr, object->f_4)) == 0)
    {
      entry = GT_LOAD_P(GenObj_rem_000e04bc_tmp, object->f_0);
    }
    else
    {
      entry = (void *) GT_LOAD_FN(GenVfn_000e04bc_1, GT_LOAD_P(GenVt_000e04bc_obj2, ((GenObj_rem_000e04bc_obj2 *) ((void *) GT_LOAD_P(GenObj_rem_000e04bc_ptr, object->f_4)))->f_0)->f_34)(((GenObj_rem_000e04bc_obj2 *) ((void *) GT_LOAD_P(GenObj_rem_000e04bc_ptr, object->f_4))), 0);
      if (entry != 0)
      {
        return 1;
      }
      entry = GT_LOAD_P(GenObj_rem_000e04bc_tmp, object->f_0);
    }
    handle2 = GT_LOAD_P(void, entry->f_a8);
    entry = gen_callee_8dc101_003049f8(handle2);
    result2 = 0;
    if ((entry == 0) && (value2 != 0))
    {
      gen_callee_bc2b2c_000e93f4(GT_LOAD_P(GenObj_rem_000e04bc_tmp, object->f_0), value2);
      result2 = value2->f_81;
    }
    handle = gen_callee_bdb3e6_0030579c();
    gen_callee_5dc352_00305a7c(handle);
    gen_callee_f69ab8_000e8ac8(GT_LOAD_P(GenObj_rem_000e04bc_tmp, object->f_0));
    if (GT_LOAD_P(GenObj_rem_000e04bc_ptr, object->f_4) == 0)
    {
      entry2 = (void *) GT_LOAD_P(GenObj_rem_000e04bc_tmp, object->f_0);
    }
    else
    {
      gen_callee_27a666_000e8ac8();
      entry2 = (void *) GT_LOAD_P(GenObj_rem_000e04bc_tmp, object->f_0);
    }
    word = GT_LOAD_FN(GenFp_000e04bc_ptr2, GT_LOAD_P(GenVt_000e04bc_ptr, entry2->f_0)->f_24);
    handle = gen_callee_33580e_00304a94(handle2);
    result = gen_callee_252c24_000d0808();
    entry = (void *) (*word)(entry2, handle, result);
    ret_val = 0;
    if (entry != 0)
    {
      entry2 = GT_LOAD_P(GenObj_rem_000e04bc_ptr, object->f_4);
      if (entry2 != 0)
      {
        word = GT_LOAD_FN(GenFp_000e04bc_ptr2, GT_LOAD_P(GenVt_000e04bc_ptr, entry2->f_0)->f_24);
        handle = gen_callee_33580e_00304a94(handle2);
        result = gen_callee_252c24_000d0808();
        entry = (void *) (*word)(entry2, handle, result);
        if (entry == 0)
        {
          return 0;
        }
      }
      entry = (void *) GT_LOAD_FN(GenVfn_000e04bc_2, GT_LOAD_P(GenVt_000e04bc_obj1, ((GenObj_rem_000e04bc_obj1 *) ((void *) GT_LOAD_P(GenObj_rem_000e04bc_tmp, object->f_0)))->f_0)->f_2c)((void *) GT_LOAD_P(GenObj_rem_000e04bc_tmp, object->f_0), result2);
      ret_val = 0;
      if (entry != 0)
      {
        entry2 = GT_LOAD_P(GenObj_rem_000e04bc_ptr, object->f_4);
        if (entry2 == 0)
        {
          entry = GT_LOAD_P(GenObj_rem_000e04bc_tmp, object->f_0);
        }
        else
        {
          entry = (void *) GT_LOAD_FN(GenVfn_000e04bc_2, GT_LOAD_P(GenVt_000e04bc_ptr, entry2->f_0)->f_2c)(entry2, result2);
          if (entry == 0)
          {
            return 0;
          }
          entry = GT_LOAD_P(GenObj_rem_000e04bc_tmp, object->f_0);
        }
        entry->f_530_u32 = 1;
        if (GT_LOAD_P(GenObj_rem_000e04bc_ptr, object->f_4) != 0)
        {
          GT_LOAD_P(GenObj_rem_000e04bc_ptr, object->f_4)->f_530 = 1;
        }
        gen_callee_1a94da_003049dc(handle2);
        ret_val = 1;
      }
    }
  }
  else
    if (GT_LOAD_P(GenObj_rem_000e04bc_tmp, object->f_0)->f_530 == 0)
  {
    ret_val = 1;
    GT_LOAD_P(GenObj_rem_000e04bc_tmp, object->f_0)->f_530 = 3;
  }
  else
  {
    ret_val = 1;
  }
  return ret_val;
}
