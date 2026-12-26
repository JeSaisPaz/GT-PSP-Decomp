/* GT PSP EBOOT 0x000e2a14 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

void r2_rem_000e2a14_op(GenObj_rem_arg0_bc3dde *object, s32 value2)
{
  GenObj_rem_000e2a14_tmp *entry;
  if (GT_LOAD_P(GenObj_rem_000e2a14_tmp, object->f_0)->f_52e == value2)
  {
    return;
  }
  gen_callee_a875ed_003304e0(((void *) GT_LOAD_P(GenObj_rem_000e2a14_tmp, object->f_0)) + 0xec);
  entry = (void *) GT_LOAD_FN(GenVfn_000e2a14_1, GT_LOAD_P(GenVt_000e2a14_obj1, ((GenObj_rem_000e2a14_obj1 *) ((void *) GT_LOAD_P(GenObj_rem_000e2a14_tmp, object->f_0)))->f_0)->f_50)((void *) GT_LOAD_P(GenObj_rem_000e2a14_tmp, object->f_0), 0xffffffff);
  if (entry == 0)
  {
    entry = GT_LOAD_P(GenObj_rem_000e2a14_tmp, object->f_0);
  }
  else
  {
    entry->f_9 = (s8) value2;
    GT_LOAD_P(GenObj_rem_000e2a14_tmp, object->f_0)->f_52e = (s8) value2;
    entry = GT_LOAD_P(GenObj_rem_000e2a14_tmp, object->f_0);
  }
  gen_callee_bdf83c_0033057c(((void *) entry) + 0xec);
  return;
}
