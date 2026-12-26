/* GT PSP EBOOT 0x000e856c - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

void r2_rem_000e856c_op(u32 value, u32 value2, GenObj_rem_arg2_7ed140 *value3)
{
  GenFrame_000e856c frame;
  GenObj_rem_000e856c_tmp *entry;
  (void) value2;
  entry = (void *) GT_LOAD_FN(GenVfn_000e856c_1, GT_LOAD_P(GenVt_000e856c_obj1, ((GenObj_rem_000e856c_obj1 *) GT_LOAD_P(GenObj_rem_000e856c_tmp, value3->f_538))->f_0)->f_74)(GT_LOAD_P(GenObj_rem_000e856c_tmp, value3->f_538), gt_ptr_from_u32(value2), value3);
  if (value3->f_b4 != 0)
  {
    frame.f_2c = value3->f_c0;
    frame.f_30 = 1;
    frame.f_28 = 0;
    frame.f_24 = entry->f_10;
    frame.f_20 = 0xffffffff;
    frame.f_1c = 0;
    frame.f_18 = 0;
    gen_callee_59f2fc_000e9d5c(value3, entry, &frame.f_30);
    entry = (void *) GT_LOAD_FN(GenVfn_000e856c_2, GT_LOAD_P(GenVt_000e856c_obj1, ((GenObj_rem_000e856c_obj1 *) GT_LOAD_P(GenObj_rem_000e856c_tmp, value3->f_538))->f_0)->f_a0)(((GenObj_rem_000e856c_obj1 *) GT_LOAD_P(GenObj_rem_000e856c_tmp, value3->f_538)));
    if (entry != 0)
    {
      gen_callee_626cc7_000ea154(value3, value);
    }
  }
  return;
}
