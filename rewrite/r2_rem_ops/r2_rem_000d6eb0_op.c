/* GT PSP EBOOT 0x000d6eb0 - leaf helper */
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

void r2_rem_000d6eb0_op(GenObj_rem_arg0_4ed693 *value, GenObj_rem_arg1_0ef104 *object2)
{
  u32 result;
  GenObj_rem_000d6eb0_ptr *entry;
  GenFp_000d6eb0_ptr2 word;
  GT_STORE_P(value->f_148_ptr2 , (void *) object2);
  if (object2 != 0)
  {
    GT_LOAD_FN(GenVfn_000d6eb0_3, GT_LOAD_P(GenVt_000d6eb0_object2, object2->f_0)->f_1c)(object2, gen_code_000e57b0, value);
    GT_LOAD_FN(GenVfn_000d6eb0_1, GT_LOAD_P(GenVt_000d6eb0_obj1, ((GenObj_rem_000d6eb0_obj1 *) GT_LOAD_P(GenObj_rem_arg1_0ef104, value->f_148_ptr1))->f_0)->f_20)(GT_LOAD_P(GenObj_rem_arg1_0ef104, value->f_148_ptr1), gen_code_000e5804, value);
    GT_LOAD_FN(GenVfn_000d6eb0_2, GT_LOAD_P(GenVt_000d6eb0_obj1, ((GenObj_rem_000d6eb0_obj1 *) GT_LOAD_P(GenObj_rem_arg1_0ef104, value->f_148_ptr1))->f_0)->f_84)(((GenObj_rem_000d6eb0_obj1 *) GT_LOAD_P(GenObj_rem_arg1_0ef104, value->f_148_ptr1)));
    if (value->f_154 != 0)
    {
      entry = (GenObj_rem_000d6eb0_ptr *) (void *) GT_LOAD_P(GenObj_rem_arg1_0ef104, value->f_148_ptr1);
      word = GT_LOAD_FN(GenFp_000d6eb0_ptr2, GT_LOAD_P(GenVt_000d6eb0_ptr, entry->f_0)->f_88);
      result = gen_callee_c6d8fe_000f0aa0(GT_LOAD_P(void, value->f_154_ptr));
      (*word)(entry, result);
      return;
    }
  }
  return;
}
