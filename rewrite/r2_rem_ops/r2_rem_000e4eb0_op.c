/* GT PSP EBOOT 0x000e4eb0 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

void r2_rem_000e4eb0_op(GenObj_rem_arg0_28ea57 *value, u32 value2, s32 value3, u32 value4, u32 value5)
{
  u8 word;
  GenObj_rem_000e4eb0_tmp *entry;
  u32 state;
  GenObj_rem_000e4eb0_ptr *entry2;
  word = 0;
  if ((value->f_2b4 != '\0') && ((word = 1, value->f_c == 0)))
  {
    word = 0;
  }
  value->f_2b5 = word;
  if (((word && (value3 != 0)) && ((entry2 = (void *) GT_LOAD_P(void, value->f_c_ptr), entry2 != 0))) && (value->f_10 != '\0'))
  {
    GT_LOAD_FN(GenVfn_000e4eb0_2, GT_LOAD_P(GenVt_000e4eb0_ptr, entry2->f_0)->f_30)(entry2, 0, gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5));
    entry = gen_callee_b97a3f_000e45e8(value);
    if (entry != 0)
    {
      GT_LOAD_FN(GenVfn_000e4eb0_1, GT_LOAD_P(GenVt_000e4eb0_obj1, ((GenObj_rem_000e4eb0_obj1 *) GT_LOAD_P(void, value->f_c_ptr))->f_0)->f_d8)(((GenObj_rem_000e4eb0_obj1 *) GT_LOAD_P(void, value->f_c_ptr)));
    }
    gen_callee_0e5d41_000e4de0(value, value2, value3, value4, value5);
    entry = GT_LOAD_P(GenObj_rem_000e4eb0_tmp, value->f_2e4);
    if (((entry != 0) && (value->f_1c != 0)) && (value->f_1c == 1))
    {
      state = (u32) entry->f_35;
      if (value->f_17 != state)
      {
        value->f_17 = state != 0;
        if (state != 0)
        {
          GT_LOAD_FN(GenVfn_000e4eb0_1, GT_LOAD_P(GenVt_000e4eb0_obj1, ((GenObj_rem_000e4eb0_obj1 *) GT_LOAD_P(void, value->f_c_ptr))->f_0)->f_5c)(((GenObj_rem_000e4eb0_obj1 *) GT_LOAD_P(void, value->f_c_ptr)));
          entry = GT_LOAD_P(GenObj_rem_000e4eb0_tmp, value->f_2e4);
        }
        else
        {
          GT_LOAD_FN(GenVfn_000e4eb0_1, GT_LOAD_P(GenVt_000e4eb0_obj1, ((GenObj_rem_000e4eb0_obj1 *) GT_LOAD_P(void, value->f_c_ptr))->f_0)->f_60)(((GenObj_rem_000e4eb0_obj1 *) GT_LOAD_P(void, value->f_c_ptr)));
          entry = GT_LOAD_P(GenObj_rem_000e4eb0_tmp, value->f_2e4);
        }
      }
      state = (u32) entry->f_34;
      if (value->f_16 != state)
      {
        value->f_16 = state != 0;
        if (state != 0)
        {
          GT_LOAD_FN(GenVfn_000e4eb0_1, GT_LOAD_P(GenVt_000e4eb0_obj1, ((GenObj_rem_000e4eb0_obj1 *) GT_LOAD_P(void, value->f_c_ptr))->f_0)->f_68)(((GenObj_rem_000e4eb0_obj1 *) GT_LOAD_P(void, value->f_c_ptr)));
        }
        else
        {
          GT_LOAD_FN(GenVfn_000e4eb0_1, GT_LOAD_P(GenVt_000e4eb0_obj1, ((GenObj_rem_000e4eb0_obj1 *) GT_LOAD_P(void, value->f_c_ptr))->f_0)->f_6c)(((GenObj_rem_000e4eb0_obj1 *) GT_LOAD_P(void, value->f_c_ptr)));
        }
      }
    }
    gen_callee_996e2e_000e4d1c(value);
    value->f_2b5 = value->f_2b4;
  }
  return;
}
