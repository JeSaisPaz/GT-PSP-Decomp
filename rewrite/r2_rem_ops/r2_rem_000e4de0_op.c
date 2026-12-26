/* GT PSP EBOOT 0x000e4de0 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

void r2_rem_000e4de0_op(GenObj_rem_arg0_22bc52 *value, u32 value2, u32 value3, u32 value4, u32 value5)
{
  GenFrame_000e4de0 frame;
  GenObj_rem_000e4de0_ptr *entry;
  GenObj_rem_000e4de0_ptr2 *entry2;
  entry = (void *) GT_LOAD_P(GenObj_rem_000e4de0_ptr2, value->f_c);
  if (entry != 0)
  {
    GT_LOAD_FN(GenVfn_000e4de0_2, GT_LOAD_P(GenVt_000e4de0_ptr, entry->f_0)->f_30)(entry, 0, gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5));
    entry2 = (void *) GT_LOAD_FN(GenVfn_000e4de0_1, GT_LOAD_P(GenVt_000e4de0_obj1, ((GenObj_rem_000e4de0_obj1 *) GT_LOAD_P(GenObj_rem_000e4de0_ptr2, value->f_c))->f_0)->f_38)(((GenObj_rem_000e4de0_obj1 *) GT_LOAD_P(GenObj_rem_000e4de0_ptr2, value->f_c)));
    frame.f_30 = entry2->f_0;
    frame.f_2c = entry2->f_4;
    frame.f_28 = entry2->f_8;
    frame.f_24 = entry2->f_c;
    gen_callee_83df52_000cd858(((void *) value) + 0x30, &frame.f_30, value2, value3, value4, value5);
    gen_callee_1669f2_000cc5bc(((void *) value) + 0x200, value4, value5);
  }
  return;
}
